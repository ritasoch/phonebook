#ifndef CONTACT_SERVICE_H
#define CONTACT_SERVICE_H

#include "Contact.h"
#include "ContactRepository.h"
#include "ContactValidator.h"
#include <memory>
#include <string>
#include <vector>

class ContactService {
private:
    std::unique_ptr<IContactRepository> repository;

public:
    ContactService(std::unique_ptr<IContactRepository> repo);

    bool addContact(const std::string& firstName, const std::string& lastName,
        const std::string& middleName, const std::string& address,
        int birthYear, int birthMonth, int birthDay,
        const std::string& email, const std::vector<Phone>& phones,
        std::string& errorMsg);

    bool updateContact(int id, const std::string& firstName, const std::string& lastName,
        const std::string& middleName, const std::string& address,
        int birthYear, int birthMonth, int birthDay,
        const std::string& email, const std::vector<Phone>& phones,
        std::string& errorMsg);

    void removeContact(int id);
    Contact getContact(int id);
    std::vector<Contact> getAllContacts();
    std::vector<Contact> searchContacts(const std::string& query);
};

#endif