#include <string>
#include <sstream>
#include <algorithm>
#include "../utils/utils.hpp"
#include "request.hpp"

void HTTP_REQ_RES::parse_and_set_method(vector<string>& split_method_version) {
    string method_str = split_method_version[0];
    if (find(VALID_HTTP_METHODS.begin(), VALID_HTTP_METHODS.end(), trim(method_str)) != VALID_HTTP_METHODS.end()) {
        this->method = HTTP_METHOD(method);
    }
    else {
        perror("Error al parsear el metodo http");
        return;
    }

    cout << "Method: " << this->method << endl;
}

void HTTP_REQ_RES::parse_and_set_version(vector<string>& split_method_version) {
    string version_str;
    if (!split_method_version.empty())
        version_str = split_method_version.back();
    if (find(SUPPORTED_HTTP_VERSIONS.begin(), SUPPORTED_HTTP_VERSIONS.end(), trim(version_str)) != SUPPORTED_HTTP_VERSIONS.end()) {
        this->http_version = version_str;
    }
    else {
        perror("Error al parsear la version http");
        return;
    }

    cout << "HTTP Version: " << this->method << endl;
}

HTTP_REQ_RES::HTTP_REQ_RES(string buffer) {
    stringstream stream(buffer);
    string _buff;

    // GET / HTTP/1.1

    // First line METHOD - VERSION
    getline(stream, _buff);
    vector<string> split_method_version = str_split(_buff, '/');

    // METHOD
    this->parse_and_set_method(split_method_version);

    // HTTP version.
    this->parse_and_set_version(split_method_version);

    // User-Agent: PostmanRuntime/7.42.0
    // Accept: */*
    // Postman-Token: a8e3910e-2345-47ae-8ab0-c584293fe16e
    // Host: localhost:8080
    // Accept-Encoding: gzip, deflate, br
    // Connection: keep-alive
};