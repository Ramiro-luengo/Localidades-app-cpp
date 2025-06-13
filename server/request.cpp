#include <sstream>
#include <algorithm>
#include <stdexcept>
#include "request.hpp"
#include "../utils/utils.hpp"
#include "../exceptions/exceptions.hpp"

using namespace std;

void _print_dict(map<string, string>& headers) {
    for (const auto& elem : headers) {
        cout << "Key: " << elem.first << endl;
        cout << "Value: " << elem.second << endl;
    }
}

void HTTP_REQ::parse_and_set_method(string method_str) {
    string trimmed_method_str = trim(method_str);
    if (find(VALID_HTTP_METHODS.begin(), VALID_HTTP_METHODS.end(), trimmed_method_str) != VALID_HTTP_METHODS.end()) {
        this->method = HTTP_METHOD(trimmed_method_str);
    }
    else {
        perror("Error al parsear el metodo http");
    }
}

void HTTP_REQ::parse_and_set_params(string route_definition, string real_route) {
    map<string, string> params;
    vector<string> split_route_def = str_split(route_definition, '/');
    vector<string> split_real_route = str_split(real_route, '/');

    for (size_t i = 0; i < split_route_def.size(); i++) {
        string current_route_elem = split_route_def[i];
        if (current_route_elem.front() == '{' && current_route_elem.back() == '}') {
            string key = current_route_elem.substr(1, current_route_elem.size() - 2);;
            if (!key.empty()) {
                params[key] = split_real_route[i];
            }
            else {
                // missing param ?
                perror("Missing param, idk what's up.");
            }
        }
    }

    if (!params.empty()) {
        this->params = params;
    }
}

void HTTP_REQ::parse_and_set_version(string version_str) {
    string trimmed_version = trim(version_str);
    if (find(SUPPORTED_HTTP_VERSIONS.begin(), SUPPORTED_HTTP_VERSIONS.end(), trimmed_version) != SUPPORTED_HTTP_VERSIONS.end()) {
        this->http_version = trimmed_version;
    }
    else {
        perror("Error al parsear la version http");
    }
}

void HTTP_REQ::parse_and_set_path(string& path_str) {
    string p = trim(path_str);
    this->path = str_split(p, '?')[0];
    this->dirty_path = p;
}

void HTTP_REQ::parse_and_set_header(string& header_str) {
    vector<string> header_key_value = str_split(header_str, ':');

    string key = trim(header_key_value[0]);
    string value = trim(header_key_value[1]);
    this->headers[key] = value;
};

void HTTP_REQ::parse_and_set_query_params() {
    if (!contains(this->dirty_path, '?')) {
        return;
    };

    const vector<string> split_data = str_split(this->dirty_path, '?');
    vector<string> params = slice(split_data, 1, split_data.size() - 1);
    string joined_params = join(params);

    vector<string> q_params = str_split(joined_params, '&');
    for (string item : q_params) {
        vector<string> item_value = str_split(item, '=');
        if (item_value.size() == 2) {
            string key = trim(item_value[0]);
            string value = trim(item_value[1]);
            this->query_params[key] = value;
        }
        else {
            throw WrongQueryParamException(item);
        }
    }
};

HTTP_REQ::HTTP_REQ(string buffer) {
    stringstream stream(buffer);
    string _buff;

    getline(stream, _buff);
    vector<string> split_method_version = str_split(_buff, ' ');
    this->parse_and_set_method(split_method_version[0]);
    this->parse_and_set_path(split_method_version[1]);
    this->parse_and_set_version(split_method_version[2]);
    this->parse_and_set_query_params();

    while (getline(stream, _buff)) {
        if (trim(_buff).empty()) {
            break;
        }
        this->parse_and_set_header(_buff);
    }

    vector<HTTP_METHOD> methods_with_body = { "POST", "PUT", "PATCH" };
    if (find(methods_with_body.begin(), methods_with_body.end(), this->method) != methods_with_body.end()) {
        int body_size;
        if (this->headers.contains("Content-Length")) {
            body_size = stoi(this->headers["Content-Length"]);
            string body_str;
            while (getline(stream, _buff)) {
                int current_buf_len = _buff.length();
                body_str += trim(_buff, make_optional<vector<char>>({ ' ', '\n', '\r' }));
            }

            int real_size = body_str.length();
            if (real_size > body_size) {
                throw BodyOutOfBoundsException(body_size, real_size);
            }
            this->body = body_str;
        }
        else {
            throw MissingHeadersException("Content-Length");
        }
    };
};