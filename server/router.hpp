#include <string>
#include <map>
#include <functional>
#include "./request.hpp"

using namespace std;

using RouteFunction = std::function<void(HTTP_REQ)>;

struct Router {
public:
    map<string, map<HTTP_METHOD, RouteFunction>> route_def;

    void execute_route(HTTP_REQ& req);

    void _method(HTTP_METHOD method, string route, RouteFunction route_fn);
    void get(string route, RouteFunction route_fn);
    void post(string route, RouteFunction route_fn);
    void put(string route, RouteFunction route_fn);
    void patch(string route, RouteFunction route_fn);
};