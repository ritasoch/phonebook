#include "ContactService.h"

ContactService::ContactService(std::unique_ptr<IContactRepository> repo)
    : repository(std::move(repo)) {
}

bool ContactService::addContact(const std::string& firstName, const std::string& lastName,
    const std::string& middleName, const std::string& address,
    int birthYear, int birthMonth, int birthDay,
    const std::string& email, const std::vector<Phone>& phones,
    std::string& errorMsg) {
    if (!ContactValidator::validateName(firstName)) {
        errorMsg = "Invalid first name";
        return false;
    }
    if (!ContactValidator::validateName(lastName)) {
        errorMsg = "Invalid last name";
        return false;
    }
    if (!ContactValidator::validateEmail(email)) {
        errorMsg = "Invalid email";
        return false;
    }
    if (phones.empty() || !ContactValidator::validatePhone(phones[0].number)) {
        errorMsg = "Invalid primary phone";
        return false;
    }
    if (!middleName.empty() && !ContactValidator::validateName(middleName)) {
        errorMsg = "Invalid middle name";
        return false;
    }
    if (birthYear > 0 || birthMonth > 0 || birthDay > 0) {
        if (!ContactValidator::validateDate(birthYear, birthMonth, birthDay)) {
            errorMsg = "Invalid birth date";
            return false;
        }
    }
    for (const auto& phone : phones) {
        if (!ContactValidator::validatePhone(phone.number)) {
            errorMsg = "Invalid phone: " + phone.number;
            return false;
        }
    }

    Contact contact(0, ContactValidator::trim(firstName), ContactValidator::trim(lastName),
        ContactValidator::trim(middleName), ContactValidator::trim(address),
        birthYear, birthMonth, birthDay, ContactValidator::trimEmail(email), phones);

    repository->add(contact);
    return true;
}

bool ContactService::updateContact(int id, const std::string& firstName, const std::string& lastName,
    const std::string& middleName, const std::string& address,
    int birthYear, int birthMonth, int birthDay,
    const std::string& email, const std::vector<Phone>& phones,
    std::string& errorMsg) {
    if (!ContactValidator::validateName(firstName)) {
        errorMsg = "Invalid first name";
        return false;
    }
    if (!ContactValidator::validateName(lastName)) {
        errorMsg = "Invalid last name";
        return false;
    }
    if (!ContactValidator::validateEmail(email)) {
        errorMsg = "Invalid email";
        return false;
    }
    if (phones.empty() || !ContactValidator::validatePhone(phones[0].number)) {
        errorMsg = "Invalid primary phone";
        return false;
    }
    if (!middleName.empty() && !ContactValidator::validateName(middleName)) {
        errorMsg = "Invalid middle name";
        return false;
    }
    if (birthYear > 0 || birthMonth > 0 || birthDay > 0) {
        if (!ContactValidator::validateDate(birthYear, birthMonth, birthDay)) {
            errorMsg = "Invalid birth date";
            return false;
        }
    }
    for (const auto& phone : phones) {
        if (!ContactValidator::validatePhone(phone.number)) {
            errorMsg = "Invalid phone: " + phone.number;
            return false;
        }
    }

    Contact contact(id, ContactValidator::trim(firstName), ContactValidator::trim(lastName),
        ContactValidator::trim(middleName), ContactValidator::trim(address),
        birthYear, birthMonth, birthDay, ContactValidator::trimEmail(email), phones);

    repository->update(contact);
    return true;
}

void ContactService::removeContact(int id) {
    repository->remove(id);
}

Contact ContactService::getContact(int id) {
    return repository->getById(id);
}

std::vector<Contact> ContactService::getAllContacts() {
    return repository->getAll();
}

std::vector<Contact> ContactService::searchContacts(const std::string& query) {
    return repository->search(query);
}