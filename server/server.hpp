#include <iostream>
#include <string>
#include <vector>
#include <optional>
#include <functional>
#include "router.hpp"

using namespace std;

using RouteFunction = std::function<void(HTTP_REQ)>;


struct server {
public:
    string url;
    string port;
    Router router;
    vector<string> middlewares;

    server(string url, string port, optional<vector<string>> middlewares = nullopt)
        : url(url), port(port), middlewares(middlewares.value_or(vector<string>())) {
    }

    void set_middlewares(vector<string> middlewares);
    void set_router(Router& router);
    void execute_route_function(HTTP_REQ& req);

    /* Start server listen in "{this->url}.{this->port}" */
    void start();
};
