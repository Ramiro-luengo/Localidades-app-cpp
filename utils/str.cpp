#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <optional>
#include <span>

using namespace std;

bool contains(string& str, char chr) {
    return str.find(chr) < str.length();
};

string trim(string& str, optional<vector<char>> trim_chars = nullopt) {
    vector<char> chars_to_trim;
    if (trim_chars == nullopt) {
        chars_to_trim = { ' ', '"', '\n', '\r' };
    }
    else {
        chars_to_trim = trim_chars.value();
    }

    string orig_str = str;
    for (auto&& char_to_remove : chars_to_trim) {
        int start_pos = 0;
        int end_pos = orig_str.length() - 1;
        while (
            start_pos < orig_str.length() && end_pos >= 0 &&
            (orig_str[start_pos] == char_to_remove || orig_str[end_pos] == char_to_remove)) {
            if (orig_str[start_pos] == char_to_remove) {
                start_pos++;
            }
            if (orig_str[end_pos] == char_to_remove) {
                end_pos--;
            }
        }
        orig_str = orig_str.substr(start_pos, (end_pos - start_pos + 1));
    }

    return orig_str;
}

vector<string> str_split(string& str, char by) {
    vector<string> results;
    string cur_value = "";
    int i = 0;

    while (i < str.length()) {
        if (str[i] == by) {
            if (!cur_value.empty()) {
                results.push_back(trim(cur_value));
                cur_value.clear();
            }
        }
        else {
            cur_value += str[i];
        }
        i++;
    }

    if (!cur_value.empty()) {
        results.push_back(trim(cur_value));
    }

    return results;
}

vector<string> find_substring(string& str, const char delimiters[3]) {
    const char start_delimiter = delimiters[0];
    const char end_delimiter = delimiters[1];

    string buff;
    vector<string> results;
    for (size_t i = 0; i < str.length(); i++) {
        if (str[i] == start_delimiter) {
            buff = str[i];
        }
        else if (str[i] == end_delimiter) {
            results.push_back(buff);
            buff = "";
        }
        if (!buff.empty()) {
            buff += str[i];
        }
    }

    return results;
}

string join(vector<string>& container, optional<char> join_by) {
    stringstream final_str;
    for (auto&& item : container) {
        if (join_by == nullopt) {
            final_str << item;
        }
        else {
            final_str << join_by.value() << item;
        }
    };
    return final_str.str();
};