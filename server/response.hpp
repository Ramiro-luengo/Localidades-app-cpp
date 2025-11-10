#include <iostream>
#include <string>
#include <map>

using namespace std;

struct HTTP_RESPONSE {
public:
    string http_version = "HTTP/1.1";
    int status_code = 200;
    string content;
    map<string, string> headers;

    HTTP_RESPONSE();
    void set_status_code(int status_code);
    void set_header(string key, string value);
    void set_content(string content);
    string& get_content_string();
    string get_response_string();
};