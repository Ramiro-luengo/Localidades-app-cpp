#include <iostream>
#include <vector>
#include <string>

using namespace std;

string trim(string& str) {
    const vector<char> trim_chars = { ' ', '"', '\n', '\r' };
    string orig_str = str;
    for (auto&& char_to_remove : trim_chars) {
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