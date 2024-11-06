#include <iostream>
#include <string>

using namespace std;


class MissingHeadersException : public exception {
private:
    const char* header_name;
public:
    MissingHeadersException(const char* header_name) {
        this->header_name = header_name;
    };

    virtual const char* what() const throw() {
        return (string("Missing header: ") + string(this->header_name)).c_str();
    }
};


class BodyOutOfBoundsException : public exception {
private:
    int body_size;
    int real_size;
public:
    BodyOutOfBoundsException(int body_size, int real_size) {
        this->body_size = body_size;
        this->real_size = real_size;
    };

    virtual const char* what() const throw() {
        string base_str = "Body in request is bigger than in headers. Body size: ";

        return (base_str + to_string(this->body_size) + "Header Body Size: " + to_string(this->real_size)).c_str();
    }
};