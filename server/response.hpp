#include <iostream>
#include <string>
#include <map>

using namespace std;

struct HTTP_RESPONSE {
public:
    string http_version;
    int status_code;
    string content;
    map<string, string> headers;

    HTTP_RESPONSE();
    void set_status_code(int status_code);
    void set_content(int content);
    void set_header(string key, string value);
};