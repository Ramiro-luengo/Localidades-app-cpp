#include <iostream>
#include <string>

using namespace std;


class MissingHeadersException : public std::exception {
private:
    std::string header_name;
    std::string message;

public:
    explicit MissingHeadersException(const char* header_name)
        : header_name(header_name),
        message(string("Missing header: ") + header_name) {
    }

    virtual const char* what() const noexcept override {
        return message.c_str();  // Return the stored message
    }
};

class BodyOutOfBoundsException : public std::exception {
private:
    int body_size;
    int real_size;
    std::string message;

public:
    BodyOutOfBoundsException(int body_size, int real_size)
        : body_size(body_size), real_size(real_size) {
        // Initialize the message with formatted string
        message = string("Body in request is bigger than in headers. Body size: ") +
            std::to_string(body_size) + string(", Header Body Size: ") + std::to_string(real_size);
    }

    virtual const char* what() const noexcept override {
        return message.c_str();  // Return the stored message
    }
};

class FailedToMatchRoute : public std::exception {
private:
    std::string route_name;
    std::string message;

public:
    explicit FailedToMatchRoute(const std::string& route_name)
        : route_name(route_name),
        message("Failed to match route: " + route_name) {
    }  // Initialize the message

    virtual const char* what() const noexcept override {
        return message.c_str();
    }
};