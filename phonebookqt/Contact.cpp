#include "Contact.h"
#include <sstream>

Contact::Contact() : id(0), birthYear(0), birthMonth(0), birthDay(0) {}

Contact::Contact(int id, const std::string& firstName, const std::string& lastName,
    const std::string& middleName, const std::string& address,
    int birthYear, int birthMonth, int birthDay,
    const std::string& email, const std::vector<Phone>& phones)
    : id(id), firstName(firstName), lastName(lastName), middleName(middleName),
    address(address), birthYear(birthYear), birthMonth(birthMonth), birthDay(birthDay),
    email(email), phones(phones) {
}

std::string Contact::toString() const {
    std::stringstream ss;
    ss << "ID: " << id << "\n"
        << "Last Name: " << lastName << "\n"
        << "First Name: " << firstName << "\n"
        << "Middle Name: " << middleName << "\n"
        << "Address: " << address << "\n"
        << "Birth Date: " << birthDay << "." << birthMonth << "." << birthYear << "\n"
        << "Email: " << email << "\n"
        << "Phones:\n";
    for (size_t i = 0; i < phones.size(); ++i) {
        std::string typeLabel;
        if (phones[i].type == "work") typeLabel = "Work";
        else if (phones[i].type == "home") typeLabel = "Home";
        else if (phones[i].type == "service") typeLabel = "Service";
        else typeLabel = phones[i].type;

        ss << "  " << (i + 1) << ". [" << typeLabel << "] " << phones[i].number << "\n";
    }
    return ss.str();
}