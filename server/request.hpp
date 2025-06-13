#include <iostream>
#include <string>
#include <optional>
#include <map>
#include <set>
#include <vector>

using namespace std;

typedef string HTTP_METHOD;

const vector<string> SUPPORTED_HTTP_VERSIONS = { "HTTP/1.1" };
const set<string> VALID_HTTP_METHODS = { "GET", "POST", "PUT", "PATCH", "DELETE" };

struct HTTP_REQ {
public:
    HTTP_METHOD method;                     // HTTP method: GET, POST, ...
    string http_version;                    // HTTP version: HTTP/1.1
    string path;                            // HTTP path: /some/random/path
    string dirty_path;                      // HTTP path: /some/random/path?with_query_params
    map<string, string> params;             // HTTP params: /something/1
    map<string, string> headers;            // HTTP headers: Content-type: text/plain
    map<string, string> query_params;       // HTTP query params: /something?some_param=1&...
    optional<string> body;                  // <optional> HTTP Req Body

    HTTP_REQ(string buffer);
    void parse_and_set_method(string method_str);
    void parse_and_set_version(string version_str);
    void parse_and_set_path(string& path_str);
    void parse_and_set_header(string& headers_str);
    void parse_and_set_params(string route_definition, string real_route);
    void parse_and_set_query_params();
};