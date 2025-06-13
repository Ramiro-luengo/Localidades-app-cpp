#include "vector.hpp"

vector<string> slice(vector<string> data, int start, int end) {
    span sliced_vec = span(data).subspan(start, end);
    vector<string> final_vec = {};
    final_vec.assign(sliced_vec.begin(), sliced_vec.end());

    return final_vec;
};