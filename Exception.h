#pragma once
#include <iostream>
#include <cstring>

// Свой класс исключений, чтобы не тянуть стандартные из STL
class AppException {
private:
    char* message;
public:
    AppException(const char* msg) {
        message = new char[strlen(msg) + 1];
        strcpy(message, msg);
    }

    AppException(const AppException& other) {
        message = new char[strlen(other.message) + 1];
        strcpy(message, other.message);
    }

    ~AppException() {
        delete[] message;
    }

    const char* what() const {
        return message;
    }
};
