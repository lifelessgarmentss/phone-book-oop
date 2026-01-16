#include "Contact.h"

Contact::Contact()
{
}

Contact::Contact(const std::string& firstName,
    const std::string& lastName,
    const std::string& email)
{
    this->firstName = firstName;
    this->lastName = lastName;
    this->email = email;
}

void Contact::setFirstName(const std::string& value)
{
    firstName = value;
}

void Contact::setLastName(const std::string& value)
{
    lastName = value;
}

void Contact::setMiddleName(const std::string& value)
{
    middleName = value;
}

void Contact::setAddress(const std::string& value)
{
    address = value;
}

void Contact::setBirthDate(const std::string& value)
{
    birthDate = value;
}

void Contact::setEmail(const std::string& value)
{
    email = value;
}

std::string Contact::getFirstName() const
{
    return firstName;
}

std::string Contact::getLastName() const
{
    return lastName;
}

std::string Contact::getMiddleName() const
{
    return middleName;
}

std::string Contact::getAddress() const
{
    return address;
}

std::string Contact::getBirthDate() const
{
    return birthDate;
}

std::string Contact::getEmail() const
{
    return email;
}

void Contact::addPhone(const PhoneNumber& phone)
{
    phones.push_back(phone);
}

std::vector<PhoneNumber> Contact::getPhones() const
{
    return phones;
}
