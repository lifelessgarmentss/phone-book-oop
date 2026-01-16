#include "ConsoleUI.h"
#include "Validator.h"
#include <iostream>

ConsoleUI::ConsoleUI(const std::string& fileName)
    : storage(fileName)
{
    auto loaded = storage.load();
    for (const Contact& c : loaded)
    {
        book.addContact(c);
    }
}

void ConsoleUI::showMenu()
{
    std::cout << "\n--- Phone Book ---\n";
    std::cout << "1. Add contact\n";
    std::cout << "2. Show contacts\n";
    std::cout << "3. Delete contact\n";

    std::cout << "4. Search contacts\n";
    std::cout << "5. Sort by last name\n";
    std::cout << "0. Exit\n";
    std::cout << "Choice: ";
}

void ConsoleUI::addContact()
{
    std::string firstName, lastName, email, phone;

    do {
        std::cout << "First name: ";
        std::cin >> firstName;
    } while (!Validator::validateName(firstName));

    do {
        std::cout << "Last name: ";
        std::cin >> lastName;
    } while (!Validator::validateName(lastName));

    do {
        std::cout << "Email: ";
        std::cin >> email;
    } while (!Validator::validateEmail(email));

    do {
        std::cout << "Phone: ";
        std::cin >> phone;
    } while (!Validator::validatePhone(phone));

    Contact c(firstName, lastName, email);
    c.addPhone(PhoneNumber("mobile", phone));

    book.addContact(c);
    storage.save(book.getAllContacts());

    std::cout << "Contact added successfully!\n";
}

void ConsoleUI::showContacts()
{
    auto& contacts = book.getAllContacts();

    if (contacts.empty())
    {
        std::cout << "No contacts.\n";
        return;
    }

    for (int i = 0; i < contacts.size(); i++)
    {
        const Contact& c = contacts[i];
        std::cout << i << ") "
            << c.getFirstName() << " "
            << c.getLastName()
            << " - " << c.getEmail() << std::endl;
    }
}

void ConsoleUI::deleteContact()
{
    int index;
    std::cout << "Enter contact index: ";
    std::cin >> index;

    if (book.removeContact(index))
    {
        storage.save(book.getAllContacts());
        std::cout << "Deleted!\n";
    }
    else
    {
        std::cout << "Invalid index!\n";
    }
}

void ConsoleUI::searchContacts()
{
    std::string text;
    std::cout << "Enter search text: ";
    std::cin >> text;

    auto results = book.search(text);

    if (results.empty())
    {
        std::cout << "Nothing found.\n";
        return;
    }

    for (const Contact& c : results)
    {
        std::cout << c.getFirstName() << " "
            << c.getLastName() << " - "
            << c.getEmail() << std::endl;
    }
}

void ConsoleUI::sortContacts()
{
    book.sortByLastName();
    storage.save(book.getAllContacts());
    std::cout << "Sorted successfully!\n";
}

void ConsoleUI::run()
{
    int choice;

    do
    {
        showMenu();
        std::cin >> choice;

        switch (choice)
        {
        case 1:
            addContact();
            break;
        case 2:
            showContacts();
            break;
        case 3:
            deleteContact();
            break;
        case 4:
            searchContacts();
            break;
        case 5:
            sortContacts();
            break;
        case 0:
            break;
        default:
            std::cout << "Unknown option\n";
        }

    } while (choice != 0);
}
