#include <map>
#include <vector>

using namespace std;

template<typename T, typename L>
vector<T> get_keys(map<T, L> _map) {
    vector<T> keys;

    for (auto it = _map.begin(); it != _map.end(); ++it) {
        keys.push_back(it->first);
    }

    return keys;
};