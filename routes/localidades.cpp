#include "localidades.hpp"

void localidades_router(Router& router) {
    router.get(
        "/localidades",
        [](HTTP_REQ& req, HTTP_RESPONSE& res) {
            res.set_content("Listado de todas las localidades");
        }
    );

    router.get(
        "/localidades/{id}",
        [](HTTP_REQ& req, HTTP_RESPONSE& res) {
            string id = req.params["id"];
            res.set_content("Detalles de la localidad con ID: " + id);
        }
    );
};