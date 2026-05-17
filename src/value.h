#pragma once
#include "common.h"
#include <variant>
#include <string>

// CVM++ supports Integers, Booleans, and Strings (mainly for variable names)
using Value = std::variant<int, bool, std::string>;

inline void printValue(const Value& value) {
    if (std::holds_alternative<int>(value)) {
        std::cout << std::get<int>(value);
    } else if (std::holds_alternative<bool>(value)) {
        std::cout << (std::get<bool>(value) ? "true" : "false");
    } else if (std::holds_alternative<std::string>(value)) {
        std::cout << std::get<std::string>(value);
    }
}
