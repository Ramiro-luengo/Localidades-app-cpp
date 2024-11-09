#include <iostream>
#include "utils/utils.hpp"
#include "server/server.hpp"

using namespace std;

int main() {
    env env;
    env.load_dotenv();

    server server("127.0.0.1", env.get<string>("PORT"));
    server.set_route(
        "/something",
        [](HTTP_REQ req) {
            cout << "Executing custom route!" << endl;
        }
    );
    server.set_route(
        "/something/{id}",
        [](HTTP_REQ req) {
            cout << "Executing route with param: " << req.params["id"] << endl;
        }
    );
    server.start();

    return 0;
}
