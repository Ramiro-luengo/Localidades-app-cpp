#include <iostream>
#include <string>
#include <vector>
#include <optional>

using namespace std;


struct server {
public:
    string url;
    string port;
    vector<string> middlewares;

    server(string url, string port, optional<vector<string>> middlewares = nullopt)
        : url(url), port(port), middlewares(middlewares.value_or(vector<string>())) {
    }

    /* Set any middlewares for the server */
    /* Can be for Auth, or anything related. */
    void set_middlewares(vector<string> middlewares);

    /* Start server listen in "{this->url}.{this->port}" */
    void start();
};
