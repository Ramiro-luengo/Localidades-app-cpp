#include "router.hpp"
#include "../utils/utils.hpp"
#include "../exceptions/exceptions.hpp"

void Router::execute_route(HTTP_REQ& req) {
    string req_route = req.path;
    vector<string> split_req_route = str_split(req_route, '/');
    vector<string> defined_routes = get_keys(this->route_def);
    string matched_route_def;
    for (auto& route : defined_routes) {
        std::vector<std::string> split_route = str_split(route, '/');

        if (split_route.size() != split_req_route.size()) {
            continue;
        }

        bool full_match = true;
        for (size_t i = 0; i < split_route.size(); i++) {
            if (split_route[i].front() == '{' && split_route[i].back() == '}') {
                continue;
            }
            else if (split_route[i] != split_req_route[i]) {
                full_match = false;
                break;
            }
        }

        if (full_match) {
            // TODO: CHECK IF ROUTE METHOD MATCHES.

            if (this->route_def[route].contains(req.method)) {
                matched_route_def = route;
                break;
            }
            else {
                throw MethodNotAllowedException(route, req.method);
            }
        }
    }

    if (matched_route_def.empty()) {
        throw FailedToMatchRouteException(req.path);
    }

    // After route has been matched, we 
    // can construct the actual route params.
    req.parse_and_set_params(matched_route_def, req_route);
    RouteFunction route_fn = this->route_def[matched_route_def][req.method];
    return route_fn(req);
};

void Router::_method(HTTP_METHOD method, string route, RouteFunction route_fn) {
    this->route_def[route].insert_or_assign(method, route_fn);
};

void Router::get(string route, RouteFunction route_fn) {
    this->_method(HTTP_METHOD("GET"), route, route_fn);
};

void Router::post(string route, RouteFunction route_fn) {
    this->_method(HTTP_METHOD("POST"), route, route_fn);
};

void Router::put(string route, RouteFunction route_fn) {
    this->_method(HTTP_METHOD("PUT"), route, route_fn);
};

void Router::patch(string route, RouteFunction route_fn) {
    this->_method(HTTP_METHOD("PATCH"), route, route_fn);
};