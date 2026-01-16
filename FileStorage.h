#pragma once
#include <string>
#include "IDataStorage.h"

class FileStorage : public IDataStorage
{
private:
    std::string fileName;

public:
    FileStorage(const std::string& fileName);

    void save(const std::vector<Contact>& contacts) override;
    std::vector<Contact> load() override;
};
