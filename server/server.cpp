#include <format>
#include <sstream>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <atomic>
#include <chrono>
#include "server.hpp"

using namespace std;

// Extrae content-length e indicación de chunked de los headers
pair<size_t, bool> parse_headers_info(const string& headers) {
    size_t content_length = 0;
    bool is_chunked = false;

    auto pos = headers.find("Content-Length:");
    if (pos == string::npos) pos = headers.find("content-length:");
    if (pos != string::npos) {
        pos += string("Content-Length:").size();
        while (pos < headers.size() && isspace((unsigned char)headers[pos])) ++pos;
        size_t eol = headers.find("\r\n", pos);
        if (eol != string::npos && eol > pos) {
            string val = headers.substr(pos, eol - pos);
            try { content_length = stoul(val); }
            catch (...) { content_length = 0; }
        }
    }

    if (headers.find("Transfer-Encoding: chunked") != string::npos ||
        headers.find("transfer-encoding: chunked") != string::npos) {
        is_chunked = true;
    }

    return { content_length, is_chunked };
}

// Lee de un fd hasta tener headers + body completo (soporta Content-Length y chunked simple)
string read_full_request_from_fd(int fd) {
    string buffer;
    char tmp[4096];
    ssize_t n;
    size_t headers_end = string::npos;
    size_t content_length = 0;
    bool is_chunked = false;
    while (true) {
        n = read(fd, tmp, sizeof(tmp));
        if (n < 0) {
            // read error; return what we have (caller will handle)
            break;
        }
        if (n == 0) break; // closed by peer
        buffer.append(tmp, tmp + n);

        if (headers_end == string::npos) {
            headers_end = buffer.find("\r\n\r\n");
            if (headers_end != string::npos) {
                string headers = buffer.substr(0, headers_end + 4);
                auto info = parse_headers_info(headers);
                content_length = info.first;
                is_chunked = info.second;

                if (!is_chunked && content_length == 0) break;
            }
        }

        if (headers_end != string::npos) {
            if (is_chunked) {
                if (buffer.find("\r\n0\r\n\r\n", headers_end) != string::npos) break;
            }
            else {
                size_t body_len = buffer.size() - (headers_end + 4);
                if (body_len >= content_length) break;
            }
        }
    }

    return buffer;
}

// Procesa una conexión: lee request completa, parsea y ejecuta la ruta
void server::process_client_connection(int client_fd, mutex& cout_mutex) {
    string buffer = read_full_request_from_fd(client_fd);

    try {
        HTTP_REQ parsed_req = HTTP_REQ(string(buffer));
        HTTP_RESPONSE res = HTTP_RESPONSE();

        this->execute_route_function(parsed_req, res);

        string response_str = res.get_response_string();
        send(client_fd, response_str.c_str(), response_str.length(), 0);
        {
            lock_guard<mutex> lg(cout_mutex);
            cout << "Response Sent" << endl;
        }
        close(client_fd);
    }
    catch (exception& ex) {
        const char* error = ex.what();
        perror(error);
        string response = "HTTP/1.1 500 ERROR\r\nContent-Type: text/plain\r\n\r\nFailed with error: " + string(error);
        send(client_fd, response.c_str(), response.length(), 0);
        {
            lock_guard<mutex> lg(cout_mutex);
            cout << "Response Sent" << endl;
        }
        close(client_fd);
    }
};

// Inicia el pool de trabajadores y devuelve el vector de threads
vector<thread> server::start_worker_pool(
    queue<int>& conn_queue,
    mutex& queue_mutex,
    condition_variable& queue_cv,
    mutex& cout_mutex,
    atomic<int>& active_workers,
    int max_threads)
{
    vector<thread> workers;
    workers.reserve(max_threads);
    for (int i = 0; i < max_threads; ++i) {
        workers.emplace_back([this, &conn_queue, &queue_mutex, &queue_cv, &cout_mutex, &active_workers]() {
            while (true) {
                int client_fd = -1;
                unique_lock<mutex> ul(queue_mutex);
                queue_cv.wait(ul, [&conn_queue]() { return !conn_queue.empty(); });
                client_fd = conn_queue.front();
                conn_queue.pop();

                if (client_fd < 0) continue;
                active_workers.fetch_add(1);
                this->process_client_connection(client_fd, cout_mutex);
                active_workers.fetch_sub(1);
            }
            });
    }

    return workers;
}

void server::execute_route_function(HTTP_REQ& req, HTTP_RESPONSE& res) {
    this->router.execute_route(req, res);
};

void server::use_router(Router& router) {
    this->router.register_from_router(router);
}

void server::start() {
    int opt = 1;
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    string complete_url = format("http://{}:{}", this->url, this->port);

    // Crear el socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Error al crear el socket");
        exit(EXIT_FAILURE);
    }

    // Configurar opciones del socket
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("Error al configurar el socket");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Configurar la dirección y el puerto
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(atoi(this->port.c_str()));

    // Vincular el socket al puerto
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Error al enlazar el socket");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Escuchar conexiones entrantes
    if (listen(server_fd, 3) < 0) {
        perror("Error al escuchar en el socket");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    cout << "Servidor escuchando en: " << complete_url << endl;

    int max_queue = this->environment.get<int>("MAX_QUEUE", 128);
    int max_threads = this->environment.get<int>("MAX_THREADS", 4);

    mutex cout_mutex;

    // Cola de sockets y sincronización
    queue<int> conn_queue;
    mutex queue_mutex;
    condition_variable queue_cv;
    atomic<int> active_workers{ 0 };

    vector<thread> workers = this->start_worker_pool(conn_queue, queue_mutex, queue_cv, cout_mutex, active_workers, max_threads);

    // Bucle principal: aceptar conexiones y encolarlas
    while (true) {
        if ((new_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Error al aceptar conexión");
            close(server_fd);
            exit(EXIT_FAILURE);
        }

        lock_guard<mutex> lg(queue_mutex);
        if ((int)conn_queue.size() >= max_queue) {
            string busy = "HTTP/1.1 503 Service Unavailable\r\nContent-Type: text/plain\r\n\r\nServer busy. Try again later.";
            send(new_socket, busy.c_str(), busy.length(), 0);
            close(new_socket);
            lock_guard<mutex> lg2(cout_mutex);
            cout << "Rejected connection: queue full (" << max_queue << ")" << endl;
            continue;
        }

        conn_queue.push(new_socket);
        queue_cv.notify_one();
    }
};
