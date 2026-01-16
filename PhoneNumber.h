#pragma once
#include <string>

class PhoneNumber
{
private:
    std::string type;
    std::string number; 

public:
    PhoneNumber();
    PhoneNumber(const std::string& type, const std::string& number);

    std::string getType() const;
    std::string getNumber() const;

    void setType(const std::string& type);
    void setNumber(const std::string& number);
};
