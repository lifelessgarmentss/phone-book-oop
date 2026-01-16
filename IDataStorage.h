#pragma once
#include <vector>
#include "Contact.h"

class IDataStorage
{
public:
    virtual void save(const std::vector<Contact>& contacts) = 0;
    virtual std::vector<Contact> load() = 0;

    virtual ~IDataStorage() {}
};
