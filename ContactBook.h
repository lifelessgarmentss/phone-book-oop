#pragma once
#include <vector>
#include "Contact.h"

class ContactBook
{
private:
    std::vector<Contact> contacts;

public:
    void addContact(const Contact& contact);
    bool removeContact(int index);

    std::vector<Contact>& getAllContacts();
    int size() const;

    // поискк
    std::vector<Contact> search(const std::string& text);

    void sortByLastName();
};
