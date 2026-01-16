#include "ContactBook.h"
#include <algorithm>

void ContactBook::addContact(const Contact& contact)
{
    contacts.push_back(contact);
}

bool ContactBook::removeContact(int index)
{
    if (index < 0 || index >= contacts.size())
        return false;

    contacts.erase(contacts.begin() + index);
    return true;
}

std::vector<Contact>& ContactBook::getAllContacts()
{
    return contacts;
}

int ContactBook::size() const
{
    return contacts.size();
}

std::vector<Contact> ContactBook::search(const std::string& text)
{
    std::vector<Contact> result;

    for (const Contact& c : contacts)
    {
        if (c.getFirstName().find(text) != std::string::npos ||
            c.getLastName().find(text) != std::string::npos ||
            c.getEmail().find(text) != std::string::npos)
        {
            result.push_back(c);
        }
    }

    return result;
}

void ContactBook::sortByLastName()
{
    std::sort(contacts.begin(), contacts.end(),
        [](const Contact& a, const Contact& b)
        {
            return a.getLastName() < b.getLastName();
        });
}
