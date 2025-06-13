#include <vector>
#include <string>
#include <optional>

using namespace std;

bool contains(string& str, char chr);
vector<string> str_split(string& str, char by);
string trim(string& str, optional<vector<char>> trim_chars = nullopt);
vector<string> find_substring(string& str, const char delimiters[3]);
string join(vector<string>& container, optional<char> join_by = nullopt);