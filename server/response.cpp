#include "response.hpp"
using namespace std;

void HTTP_RESPONSE::set_status_code(int status_code) {
    this->status_code = status_code;
};

void HTTP_RESPONSE::set_content(int content) {
    this->content = content;
};

void HTTP_RESPONSE::set_header(string key, string value) {
    this->headers[key] = value;
};

HTTP_RESPONSE::HTTP_RESPONSE() {

}