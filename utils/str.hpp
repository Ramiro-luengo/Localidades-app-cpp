#include <vector>
#include <string>
#include <optional>

vector<string> str_split(string& str, char by);
string trim(string& str, optional<vector<char>> trim_chars = nullopt);
vector<string> find_substring(string& str, const char delimiters[3]);