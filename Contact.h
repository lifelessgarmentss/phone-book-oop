#pragma once
#include <string>
#include <vector>
#include "PhoneNumber.h"


class Contact
{
private:
    std::string firstName;
    std::string lastName;
    std::string middleName;
    std::string address;
    std::string birthDate;
    std::string email;

    std::vector<PhoneNumber> phones;



public:
    Contact();

    Contact(const std::string& firstName,
        const std::string& lastName,
        const std::string& email);

    
    void setFirstName(const std::string& value);
    void setLastName(const std::string& value);
    void setMiddleName(const std::string& value);
    void setAddress(const std::string& value);
    void setBirthDate(const std::string& value);
    void setEmail(const std::string& value);

    
    std::string getFirstName() const;
    std::string getLastName() const;
    std::string getMiddleName() const;
    std::string getAddress() const;
    std::string getBirthDate() const;
    std::string getEmail() const;

    
    void addPhone(const PhoneNumber& phone);
    std::vector<PhoneNumber> getPhones() const; //telefon
};
