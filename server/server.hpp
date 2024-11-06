#include <iostream>
#include <string>
#include <vector>
#include <optional>
#include <functional>
#include "request.hpp"

using namespace std;

using RouteFunction = std::function<void(HTTP_REQ)>;


struct server {
public:
    string url;
    string port;
    vector<string> middlewares;
    map<string, RouteFunction> route_def;

    server(string url, string port, optional<vector<string>> middlewares = nullopt)
        : url(url), port(port), middlewares(middlewares.value_or(vector<string>())) {
    }

    /* Set any middlewares for the server */
    /* Can be for Auth, or anything related. */
    void set_middlewares(vector<string> middlewares);
    void set_route(string path, RouteFunction route);
    void execute_route_function(HTTP_REQ& req);

    /* Start server listen in "{this->url}.{this->port}" */
    void start();
};
