#include <iostream>
#include <string>
#include <optional>
#include <mutex>
#include <thread>
#include <queue>
#include <condition_variable>
#include <functional>
#include "../utils/utils.hpp"
#include "../exceptions/exceptions.hpp"
#include "router.hpp"

using namespace std;

struct server {
public:
    string url;
    string port;
    env environment;
    Router router;
    vector<string> middlewares;

    server(string url, string port, env environment, optional<vector<string>> middlewares = nullopt)
        : url(url), port(port), environment(environment), middlewares(middlewares.value_or(vector<string>())) {
        this->router = Router();
    }

    void set_middlewares(vector<string> middlewares);
    void use_router(Router& router);
    void execute_route_function(HTTP_REQ& req, HTTP_RESPONSE& resp);
    void process_client_connection(int client_fd, mutex& cout_mutex);
    vector<thread> start_worker_pool(queue<int>& conn_queue,
        mutex& queue_mutex,
        condition_variable& queue_cv,
        mutex& cout_mutex,
        atomic<int>& active_workers,
        int max_threads);

    /* Start server listen in "{this->url}.{this->port}" */
    void start();
};
