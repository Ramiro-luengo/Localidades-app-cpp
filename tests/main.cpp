#include <iostream>
#include <vector>
#include <functional>
#include <string>
#include <exception>
#include "./test_utils.hpp"
#include "../utils/utils.hpp"

using namespace std;

REGISTER_TEST(test_str_split) {
    string a = "12345";
    vector<string> b = str_split(a, '?');
    string result = join(b);

    CHECK_MSG(result == "12345", "Esperando 12345 pero obtuve " + result);
}

REGISTER_TEST(test_join) {
    vector<string> v = { "123", "456" };
    string result = join(v);

    CHECK_MSG(result == "123456", "Esperado 123456 pero obtuve " + result);
}

// REGISTER_TEST(test_fail_example) {
//     CHECK_MSG(2 + 2 == 5, "2 + 2 no es 5");
// }

int main() {
    vector<string> errors;
    size_t passed = 0;

    cout << "Corriendo tests...\n\n";

    for (size_t i = 0; i < test_registry.size(); ++i) {
        try {
            test_registry[i]();
            cout << "✔️  " << test_names[i] << " PASÓ\n";
            ++passed;
        }
        catch (const exception& e) {
            cout << "❌ " << test_names[i] << " FALLÓ: " << e.what() << "\n";
            errors.push_back(test_names[i] + ": " + e.what());
        }
        catch (...) {
            cout << "❌ " << test_names[i] << " FALLÓ: excepción desconocida\n";
            errors.push_back(test_names[i] + ": excepción desconocida");
        }
    }

    cout << "\nResumen: " << passed << " / " << test_registry.size() << " tests pasaron.\n";

    if (!errors.empty()) {
        cout << "\nDetalles de errores:\n";
        for (const auto& err : errors) {
            cout << " - " << err << "\n";
        }
        return 1;
    }
};
