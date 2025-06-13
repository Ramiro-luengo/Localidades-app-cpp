#include <filesystem>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "dotenv.hpp"
#include "str.hpp"

using namespace std;

template <>
string env::get<string>(const string& key) {
    return this->_values[key];
}

template <>
int env::get<int>(const std::string& key) {
    try {
        return std::stoi(_values[key]);
    }
    catch (const std::invalid_argument& e) {
        throw std::runtime_error("Invalid integer for key: " + key);
    }
    catch (const std::out_of_range& e) {
        throw std::runtime_error("Integer out of range for key: " + key);
    }
}

template <>
void env::set<string>(const string& key, string value) {
    this->_values[key] = value;
}

void env::load_dotenv() {
    filesystem::path cwd = filesystem::current_path() / ".env";
    ifstream file(cwd.string());
    string line;
    while (getline(file, line)) {
        string trimmed_line = trim(line);
        vector<string> split_values = str_split(trimmed_line, '=');

        string key_name = split_values[0];
        string value = split_values[1];
        this->set<string>(key_name, value);
    }
    file.close();
}