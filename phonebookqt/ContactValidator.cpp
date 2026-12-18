#include "ContactValidator.h"
#include <regex>
#include <algorithm>
#include <ctime>
#include <vector>

std::string ContactValidator::trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (std::string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, (last - first + 1));
}

std::string ContactValidator::trimEmail(const std::string& email) {
    std::string trimmed = trim(email);
    size_t atPos = trimmed.find('@');
    if (atPos == std::string::npos) return trimmed;

    std::string user = trim(trimmed.substr(0, atPos));
    std::string domain = trim(trimmed.substr(atPos + 1));

    return user + "@" + domain;
}

bool ContactValidator::validateName(const std::string& name) {
    std::string trimmed = trim(name);
    if (trimmed.empty()) return false;

    std::vector<unsigned int> cps;
    size_t i = 0;
    while (i < trimmed.size()) {
        unsigned char c = static_cast<unsigned char>(trimmed[i]);
        unsigned int cp;
        int extra;
        if (c < 0x80) { cp = c;         extra = 0; }
        else if ((c & 0xE0) == 0xC0) { cp = c & 0x1F;  extra = 1; }
        else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F;  extra = 2; }
        else if ((c & 0xF8) == 0xF0) { cp = c & 0x07;  extra = 3; }
        else return false;

        if (i + extra >= trimmed.size()) return false;
        for (int j = 1; j <= extra; ++j) {
            unsigned char cc = static_cast<unsigned char>(trimmed[i + j]);
            if ((cc & 0xC0) != 0x80) return false;
            cp = (cp << 6) | (cc & 0x3F);
        }
        cps.push_back(cp);
        i += extra + 1;
    }

    auto isLetter = [](unsigned int cp) {
        return (cp >= 'a' && cp <= 'z') || (cp >= 'A' && cp <= 'Z')
            || (cp >= 0x0410 && cp <= 0x042F)
            || (cp >= 0x0430 && cp <= 0x044F)
            || cp == 0x0401 || cp == 0x0451;
        };
    auto isDigit = [](unsigned int cp) { return cp >= '0' && cp <= '9'; };
    auto isSpaceDash = [](unsigned int cp) { return cp == ' ' || cp == '-'; };

    if (!isLetter(cps[0]))        return false;
    if (isSpaceDash(cps.back()))  return false;
    for (unsigned int cp : cps) {
        if (!isLetter(cp) && !isDigit(cp) && !isSpaceDash(cp))
            return false;
    }
    return true;
}

bool ContactValidator::validateEmail(const std::string& email) {
    std::string trimmed = trim(email);
    size_t atPos = trimmed.find('@');
    if (atPos == std::string::npos) return false;

    std::string user = trim(trimmed.substr(0, atPos));
    std::string domain = trim(trimmed.substr(atPos + 1));

    if (user.empty() || domain.empty()) return false;

    std::regex emailRegex("^[a-zA-Z0-9]+$");
    return std::regex_match(user, emailRegex) && std::regex_match(domain, emailRegex);
}

bool ContactValidator::validatePhone(const std::string& phone) {
    std::string trimmed = trim(phone);
    std::regex phoneRegex("^(\\+7|8)(\\(\\d{3}\\)|\\d{3})\\d{3}(-?\\d{2}){2}$");
    return std::regex_match(trimmed, phoneRegex);
}

bool ContactValidator::isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

bool ContactValidator::validateDate(int year, int month, int day) {
    if (month < 1 || month > 12 || day < 1) return false;

    int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (isLeapYear(year)) daysInMonth[1] = 29;
    if (day > daysInMonth[month - 1]) return false;

    std::time_t t = std::time(nullptr);
    std::tm now{};
    localtime_s(&now, &t);
    int currentYear = now.tm_year + 1900;
    int currentMonth = now.tm_mon + 1;
    int currentDay = now.tm_mday;

    if (year > currentYear) return false;
    if (year == currentYear && month > currentMonth) return false;
    if (year == currentYear && month == currentMonth && day >= currentDay) return false;

    return true;
}

bool ContactValidator::validateContact(const std::string& firstName, const std::string& lastName,
    const std::string& email, const std::vector<std::string>& phones) {
    if (!validateName(firstName)) return false;
    if (!validateName(lastName)) return false;
    if (!validateEmail(email)) return false;
    if (phones.empty() || !validatePhone(phones[0])) return false;
    for (const auto& phone : phones) {
        if (!validatePhone(phone)) return false;
    }
    return true;
}