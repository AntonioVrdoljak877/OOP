#pragma once
#include <string>

class Animal {
public:
    virtual int legs() const = 0;
    virtual std::string species() const = 0;
    virtual ~Animal() = default;
};