#pragma once
#include <string>

class Validator
{
public:
    static bool validateName(const std::string& value);
    static bool validateEmail(const std::string& value);
    static bool validatePhone(const std::string& value);
};
