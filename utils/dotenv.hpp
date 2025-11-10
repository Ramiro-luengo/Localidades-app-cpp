#include <iostream>
#include <fstream>
#include <map>
#include <string>

using namespace std;

struct env {
private:
    map<string, string> _values;

public:
    void load_dotenv();

    template <typename T>
    T get(const string& key, const T& default_value = T());

    template <typename T>
    void set(const string& key, T value);
};