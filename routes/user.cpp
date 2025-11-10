#include "user.hpp"

void user_router(Router& router) {
    router.get("/users", [](HTTP_REQ& req, HTTP_RESPONSE& res) {
        cout << "Fetching all users..." << endl;
        res.set_content("List of users");
        });

    router.get("/users/{id}", [](HTTP_REQ& req, HTTP_RESPONSE& res) {
        string user_id = req.params["id"];
        cout << "Fetching user with ID: " << user_id << endl;
        res.set_content("User details for ID: " + user_id);
        });

    router.post("/users", [](HTTP_REQ& req, HTTP_RESPONSE& res) {
        cout << "Creating a new user..." << endl;
        res.set_content("New user created");
        });
}