#include <string>
#include <map>
#include <functional>
#include "./request.hpp"
#include "./response.hpp"

using namespace std;

using RouteFunction = std::function<void(HTTP_REQ, HTTP_RESPONSE)>;

struct Router {
public:
    map<string, map<HTTP_METHOD, RouteFunction>> route_def;

    void execute_route(HTTP_REQ& req, HTTP_RESPONSE& resp);

    void _method(HTTP_METHOD method, string route, RouteFunction route_fn);
    void get(string route, RouteFunction route_fn);
    void post(string route, RouteFunction route_fn);
    void put(string route, RouteFunction route_fn);
    void patch(string route, RouteFunction route_fn);
};