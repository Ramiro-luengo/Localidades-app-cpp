#ifndef DOTENV_HPP
#define DOTENV_HPP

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
    T get(const string& key);

    template <typename T>
    void set(const string& key, T value);
};

#endif  // DOTENV_HPP