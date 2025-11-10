#include <iostream>
#include "server/server.hpp"
#include "routes/routes.hpp"

using namespace std;

int main() {
    env env;
    env.load_dotenv();
    Router app_routes = app_router();

    server server("127.0.0.1", env.get<string>("PORT"), env);
    server.use_router(app_routes);
    server.start();

    return 0;
}
