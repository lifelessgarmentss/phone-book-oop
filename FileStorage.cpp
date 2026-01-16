#include "FileStorage.h"
#include <fstream>
#include <sstream>

FileStorage::FileStorage(const std::string& fileName)
{
    this->fileName = fileName;
}

void FileStorage::save(const std::vector<Contact>& contacts)
{
    std::ofstream file(fileName);

    for (const Contact& c : contacts)
    {
        file << c.getFirstName() << ";"
            << c.getLastName() << ";"
            << c.getMiddleName() << ";"
            << c.getAddress() << ";"
            << c.getBirthDate() << ";"
            << c.getEmail();

        for (const PhoneNumber& p : c.getPhones())
        {
            file << ";" << p.getType() << "," << p.getNumber();
        }

        file << std::endl;
    }

    file.close();
}

std::vector<Contact> FileStorage::load()
{
    std::vector<Contact> result;
    std::ifstream file(fileName);

    if (!file.is_open())
        return result;

    std::string line;

    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string part;

        std::vector<std::string> parts;

        while (std::getline(ss, part, ';'))
        {
            parts.push_back(part);
        }

        if (parts.size() < 6)
            continue;

        Contact c(parts[0], parts[1], parts[5]);
        c.setMiddleName(parts[2]);
        c.setAddress(parts[3]);
        c.setBirthDate(parts[4]);

        for (size_t i = 6; i < parts.size(); i++)
        {
            std::string phonePart = parts[i];
            size_t pos = phonePart.find(',');

            if (pos != std::string::npos)
            {
                std::string type = phonePart.substr(0, pos);
                std::string number = phonePart.substr(pos + 1);
                c.addPhone(PhoneNumber(type, number));
            }
        }

        result.push_back(c);
    }

    file.close();
    return result;
}
