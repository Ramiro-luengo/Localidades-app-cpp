#pragma once

#include <string>
#include <map>
#include <functional>
#include "./request.hpp"
#include "./response.hpp"

using namespace std;

using RouteFunction = std::function<void(HTTP_REQ&, HTTP_RESPONSE&)>;

struct Router {
public:
    map<string, map<HTTP_METHOD, RouteFunction>> route_def;
    string prefix;

    void execute_route(HTTP_REQ& req, HTTP_RESPONSE& resp);                 // Executes the route based on req

    void _method(HTTP_METHOD method, string route, RouteFunction route_fn); // Internal method to register a route
    void get(string route, RouteFunction route_fn);                         // Registers a GET route
    void post(string route, RouteFunction route_fn);                        // Registers a POST route
    void put(string route, RouteFunction route_fn);                         // Registers a PUT route
    void patch(string route, RouteFunction route_fn);                       // Registers a PATCH route

    void register_from_router(Router& router);                              // Registers routes from another router into this router

    Router(optional<string> prefix = nullopt);                              // Constructor with optional prefix for all routes
};