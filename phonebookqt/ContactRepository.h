#ifndef CONTACT_REPOSITORY_H
#define CONTACT_REPOSITORY_H

#include "Contact.h"
#include <vector>
#include <string>

class IContactRepository {
public:
    virtual ~IContactRepository() = default;
    virtual void add(const Contact& contact) = 0;
    virtual void remove(int id) = 0;
    virtual void update(const Contact& contact) = 0;
    virtual Contact getById(int id) = 0;
    virtual std::vector<Contact> getAll() = 0;
    virtual std::vector<Contact> search(const std::string& query) = 0;
};

#endif