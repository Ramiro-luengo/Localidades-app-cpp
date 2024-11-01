#include <string>
#include <iostream>
#include <format>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include "server.hpp"
#include "request.hpp"

using namespace std;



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

        cout << "Solicitud recibida:\n" << buffer << endl;

        HTTP_REQ_RES parsed_req = HTTP_REQ_RES(string(buffer));

        if (parsed_req.method == "") {
            string response = "HTTP/1.1 500 ERROR\r\nContent-Type: text/plain\r\n\r\nFailed to parse the request.";
            send(new_socket, response.c_str(), response.length(), 0);
        }
        else {
            string response = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nHello, World!";
            send(new_socket, response.c_str(), response.length(), 0);
        }

        cout << "Respuesta enviada\n";
        // Cerrar la conexión
        close(new_socket);
    }

    // Cerrar el socket del servidor
    close(server_fd);
}