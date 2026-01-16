#pragma once
#include <vector>
#include "Contact.h"

#include <libpq-fe.h> 

class PostgresStorage
{
public:
    PostgresStorage();
    ~PostgresStorage();

    void saveContact(const Contact& c);
    std::vector<Contact> loadAll();

private:
    PGconn* conn;
};
