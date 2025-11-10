#include "routes.hpp"

Router app_router() {
    Router router = Router("/api");

    vector<void(*)(Router&)> routers = {
        localidades_router,
        user_router
    };

    for (auto& r : routers) {
        r(router);
    }

    return router;
}