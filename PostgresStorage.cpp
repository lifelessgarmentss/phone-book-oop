#include "PostgresStorage.h"
#include <libpq-fe.h>
#include <iostream>

PostgresStorage::PostgresStorage()
{
    conn = PQconnectdb("host=localhost port=5432 dbname=phonebook_db user=postgres password=123");

    if (PQstatus(conn) != CONNECTION_OK)
        std::cout << "DB connection failed: " << PQerrorMessage(conn) << std::endl;
    else
        std::cout << "Connected to PostgreSQL successfully!" << std::endl;
}

PostgresStorage::~PostgresStorage()
{
    PQfinish(conn);
}

void PostgresStorage::saveContact(const Contact& c)
{
    std::string query =
        "INSERT INTO contacts(first_name,last_name,middle_name,address,birth_date,email) VALUES('" +
        c.getFirstName() + "','" +
        c.getLastName() + "','" +
        c.getMiddleName() + "','" +
        c.getAddress() + "','" +
        c.getBirthDate() + "','" +
        c.getEmail() + "') RETURNING id;";

    PGresult* res = PQexec(conn, query.c_str());
    int contactId = atoi(PQgetvalue(res, 0, 0));
    PQclear(res);

    for (const PhoneNumber& p : c.getPhones())
    {
        std::string q =
            "INSERT INTO phones(contact_id,type,number) VALUES(" +
            std::to_string(contactId) + ",'" +
            p.getType() + "','" +
            p.getNumber() + "');";

        PGresult* r = PQexec(conn, q.c_str());
        PQclear(r);
    }
}

std::vector<Contact> PostgresStorage::loadAll()
{
    std::vector<Contact> result;

    PGresult* res = PQexec(conn, "SELECT * FROM contacts");
    int rows = PQntuples(res);

    for (int i = 0; i < rows; i++)
    {
        Contact c(
            PQgetvalue(res, i, 1),
            PQgetvalue(res, i, 2),
            PQgetvalue(res, i, 6)
        );

        c.setMiddleName(PQgetvalue(res, i, 3));
        c.setAddress(PQgetvalue(res, i, 4));
        c.setBirthDate(PQgetvalue(res, i, 5));

        int id = atoi(PQgetvalue(res, i, 0));

        std::string q = "SELECT type,number FROM phones WHERE contact_id=" + std::to_string(id);
        PGresult* pr = PQexec(conn, q.c_str());

        for (int j = 0; j < PQntuples(pr); j++)
            c.addPhone(PhoneNumber(PQgetvalue(pr, j, 0), PQgetvalue(pr, j, 1)));

        PQclear(pr);
        result.push_back(c);
    }

    PQclear(res);
    return result;
}
