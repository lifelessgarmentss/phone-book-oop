#include "Validator.h"
#include <regex>

bool Validator::validateName(const std::string& value)
{
    std::regex pattern("^[A-Za-zА-Яа-я][A-Za-zА-Яа-я0-9 .-]*[A-Za-zА-Яа-я0-9]$");
    return std::regex_match(value, pattern);
}

bool Validator::validateEmail(const std::string& value)
{
    std::regex pattern("^[A-Za-z0-9]+@[A-Za-z0-9]+\\.[A-Za-z0-9]+$");
    return std::regex_match(value, pattern);
}

bool Validator::validatePhone(const std::string& value)
{
    std::regex pattern("^(\\+7|8)(\\(\\d{3}\\)|\\d{3})\\d{3}(-?\\d{2}){2}$");
    return std::regex_match(value, pattern);
}
