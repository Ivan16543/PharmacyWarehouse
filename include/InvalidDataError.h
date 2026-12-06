#pragma once
#include <stdexcept>

class InvalidDataError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};