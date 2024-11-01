#include <iostream>
#include <string>
#include <optional>
#include <map>
#include <set>

using namespace std;

typedef string HTTP_METHOD;
const vector<string> SUPPORTED_HTTP_VERSIONS = { "1.1" };


const set<string> VALID_HTTP_METHODS = { "GET", "POST", "PUT", "PATCH", "DELETE" };

struct HTTP_REQ_RES {
public:
    HTTP_METHOD method;
    string http_version;
    map<string, string> headers;
    optional<string> body;

    void parse_and_set_method(vector<string>& split_method_version);
    void parse_and_set_version(vector<string>& split_method_version);
    HTTP_REQ_RES(string buffer);
};