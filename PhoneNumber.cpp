#include "PhoneNumber.h"




PhoneNumber::PhoneNumber()
{
}

PhoneNumber::PhoneNumber(const std::string& type, const std::string& number)
{
    this->type = type;
    this->number = number;
}

std::string PhoneNumber::getType() const
{
    return type;
}

std::string PhoneNumber::getNumber() const
{
    return number;
}

void PhoneNumber::setType(const std::string& type)
{
    this->type = type;
}


void PhoneNumber::setNumber(const std::string& number)
{
    this->number = number;
}
