#include "response.hpp"
using namespace std;

void HTTP_RESPONSE::set_status_code(int status_code) {
    this->status_code = status_code;
};

void HTTP_RESPONSE::set_content(string content) {
    this->content = content;
};

string& HTTP_RESPONSE::get_content_string() {
    return this->content;
};

void HTTP_RESPONSE::set_header(string key, string value) {
    this->headers[key] = value;
};

string HTTP_RESPONSE::get_response_string() {
    string response;

    // Check if content-length header is not already set.
    if (this->headers.find("Content-Length") == this->headers.end()) {
        this->set_header("Content-Length", to_string(this->content.size()));
    }

    response += this->http_version + " " + to_string(this->status_code) + " \r\n";

    for (const auto& [key, value] : this->headers) {
        response += key + ": " + value + "\r\n";
    }

    response += "\r\n" + this->get_content_string();

    return response;
};

HTTP_RESPONSE::HTTP_RESPONSE() {
    this->set_header("Content-Type", "text/plain"); // default header
};