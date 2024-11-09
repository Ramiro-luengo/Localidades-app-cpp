#include <format>
#include <sstream>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include "server.hpp"
#include "../utils/utils.hpp"
#include "../exceptions/exceptions.hpp"

using namespace std;

void server::set_route(string path, RouteFunction route) {
    this->route_def[path] = route;
}

void server::execute_route_function(HTTP_REQ& req) {
    string req_route = req.path;
    vector<string> split_req_route = str_split(req_route, '/');
    vector<string> defined_routes = get_keys(this->route_def);
    string matched_route_def;
    for (auto& route : defined_routes) {
        std::vector<std::string> split_route = str_split(route, '/');

        if (split_route.size() != split_req_route.size()) {
            continue;
        }

        bool full_match = true;
        for (size_t i = 0; i < split_route.size(); i++) {
            if (split_route[i].front() == '{' && split_route[i].back() == '}') {
                continue;
            }
            else if (split_route[i] != split_req_route[i]) {
                full_match = false;
                break;
            }
        }

        if (full_match) {
            matched_route_def = route;
            break;
        }
    }

    if (matched_route_def.empty()) {
        throw FailedToMatchRoute(req.path);
    }

    // After route has been matched, we 
    // can construct the actual route params.
    req.parse_and_set_params(matched_route_def, req_route);
    RouteFunction route_fn = this->route_def[matched_route_def];
    return route_fn(req);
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

    while (true) {
        // Aceptar una nueva conexión
        if ((new_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Error al aceptar conexión");
            close(server_fd);
            exit(EXIT_FAILURE);
        }

        // Leer la solicitud HTTP
        char buffer[30000] = { 0 };
        read(new_socket, buffer, 30000);

        try {
            HTTP_REQ parsed_req = HTTP_REQ(string(buffer));

            this->execute_route_function(parsed_req);

            string response = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nHello, World!";
            send(new_socket, response.c_str(), response.length(), 0);
            cout << "Response Sent" << endl;
            close(new_socket);
        }
        catch (exception& ex) {
            const char* error = ex.what();
            perror(error);
            string response = "HTTP/1.1 500 ERROR\r\nContent-Type: text/plain\r\n\r\nFailed with error: " + string(error);
            send(new_socket, response.c_str(), response.length(), 0);
            cout << "Response Sent" << endl;
            close(new_socket);
            continue;
        }
    }

    // Cerrar el socket del servidor
    close(server_fd);
}