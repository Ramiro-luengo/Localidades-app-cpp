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
        message = string("Body in request is bigger than in headers. Body size: ") +
            std::to_string(body_size) + string(", Header Body Size: ") + std::to_string(real_size);
    }

    virtual const char* what() const noexcept override {
        return message.c_str();
    }
};

class FailedToMatchRouteException : public std::exception {
private:
    std::string route_name;
    std::string message;

public:
    explicit FailedToMatchRouteException(const std::string& route_name)
        : route_name(route_name),
        message("Failed to match route: " + route_name) {
    }

    virtual const char* what() const noexcept override {
        return message.c_str();
    }
};

class MethodNotAllowedException : public std::exception {
private:
    std::string route_name;
    std::string method;
    std::string message;

public:
    explicit MethodNotAllowedException(const std::string& route_name, const std::string& method)
        : route_name(route_name), method(method),
        message("Method: " + method + " not allowed for route: " + route_name) {
    }

    virtual const char* what() const noexcept override {
        return message.c_str();
    }
};

class WrongQueryParamException : public std::exception {
private:
    std::string message;
    std::string query_param;


public:
    explicit WrongQueryParamException(const std::string& query_param)
        : query_param(query_param),
        message("Query param parsing failed for " + query_param) {
    }

    virtual const char* what() const noexcept override {
        return message.c_str();
    }
};