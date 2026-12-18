#ifndef CONTACT_H
#define CONTACT_H

#include <string>
#include <vector>

struct Phone {
    std::string type;
    std::string number;
};

class Contact {
public:
    int id;
    std::string firstName;
    std::string lastName;
    std::string middleName;
    std::string address;
    int birthYear;
    int birthMonth;
    int birthDay;
    std::string email;
    std::vector<Phone> phones;

    Contact();
    Contact(int id, const std::string& firstName, const std::string& lastName,
        const std::string& middleName, const std::string& address,
        int birthYear, int birthMonth, int birthDay,
        const std::string& email, const std::vector<Phone>& phones);
    std::string toString() const;
};

#endif