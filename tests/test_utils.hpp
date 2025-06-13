#include <iostream>
#include <functional>
using namespace std;

vector<function<void()>> test_registry;
vector<string> test_names;

#define REGISTER_TEST(fn)           \
    void fn();                      \
    struct _reg_##fn {              \
        _reg_##fn() {               \
            test_registry.push_back(fn); \
            test_names.push_back(#fn);   \
        }                           \
    } _reg_instance_##fn;           \
    void fn()

#define CHECK_MSG(cond, msg) \
    do { \
        if (!(cond)) throw std::runtime_error(std::string("Fallo: ") + msg); \
    } while (0)

