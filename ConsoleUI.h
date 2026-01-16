#pragma once
#include "ContactBook.h"
#include "FileStorage.h"

class ConsoleUI
{
private:
    ContactBook book;
    FileStorage storage;

    void showMenu();
    void addContact();
    void showContacts();
    void deleteContact();
    void searchContacts();
    void sortContacts();

public:
    ConsoleUI(const std::string& fileName);
    void run();
};
