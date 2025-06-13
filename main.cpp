#include <iostream>
#include "utils/utils.hpp"
#include "server/server.hpp"

using namespace std;

int main() {
    env env;
    env.load_dotenv();
    Router router;

    server server("127.0.0.1", env.get<string>("PORT"));
    router.get(
        "/something",
        [](HTTP_REQ req, HTTP_RESPONSE res) {
            cout << "Executing custom route!" << endl;
        }
    );
    router.post(
        "/something/{id}",
        [](HTTP_REQ req, HTTP_RESPONSE res) {
            cout << "Executing route with param: " << req.params["id"] << endl;
        }
    );
    router.post(
        "/ramiro",
        [](HTTP_REQ req, HTTP_RESPONSE res) {
            cout << "Executing route with param: " << req.query_params["some_param"] << endl;
        }
    );

    server.set_router(router);
    server.start();

    return 0;
}
