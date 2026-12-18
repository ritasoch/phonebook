#ifndef CONTACT_VALIDATOR_H
#define CONTACT_VALIDATOR_H

#include <string>
#include <vector>

class ContactValidator {
public:
    static std::string trim(const std::string& str);
    static std::string trimEmail(const std::string& email);
    static bool validateName(const std::string& name);
    static bool validateEmail(const std::string& email);
    static bool validatePhone(const std::string& phone);
    static bool validateDate(int year, int month, int day);
    static bool isLeapYear(int year);
    static bool validateContact(const std::string& firstName, const std::string& lastName,
        const std::string& email, const std::vector<std::string>& phones);
};

#endif