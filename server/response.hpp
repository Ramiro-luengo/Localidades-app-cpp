#include <iostream>
#include <string>
#include <map>

using namespace std;


struct HTTP_RESPONSE {
    string content;
    map<string, string> headers;
};