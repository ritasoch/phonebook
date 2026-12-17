#include "FileContactRepository.h"
#include <sstream>
#include <algorithm>

FileContactRepository::FileContactRepository(const std::string& filename)
    : filename(filename), nextId(1) {
    loadFromFile();
}

std::string FileContactRepository::escapeJson(const std::string& str) {
    std::string result;
    for (char c : str) {
        switch (c) {
        case '"': result += "\\\""; break;
        case '\\': result += "\\\\"; break;
        case '\n': result += "\\n"; break;
        case '\r': result += "\\r"; break;
        case '\t': result += "\\t"; break;
        default: result += c;
        }
    }
    return result;
}

std::string FileContactRepository::unescapeJson(const std::string& str) {
    std::string result;
    for (size_t i = 0; i < str.size(); ++i) {
        if (str[i] == '\\' && i + 1 < str.size()) {
            switch (str[i + 1]) {
            case '"': result += '"'; ++i; break;
            case '\\': result += '\\'; ++i; break;
            case 'n': result += '\n'; ++i; break;
            case 'r': result += '\r'; ++i; break;
            case 't': result += '\t'; ++i; break;
            default: result += str[i];
            }
        }
        else {
            result += str[i];
        }
    }
    return result;
}

void FileContactRepository::loadFromFile() {
    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string content((std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>());
    file.close();

    size_t pos = 0;
    auto skipWhitespace = [&]() {
        while (pos < content.size() && std::isspace(content[pos])) ++pos;
        };

    auto readString = [&]() -> std::string {
        skipWhitespace();
        if (pos >= content.size() || content[pos] != '"') return "";
        ++pos;
        std::string result;
        while (pos < content.size() && content[pos] != '"') {
            if (content[pos] == '\\' && pos + 1 < content.size()) {
                result += content[pos];
                result += content[pos + 1];
                pos += 2;
            }
            else {
                result += content[pos++];
            }
        }
        if (pos < content.size()) ++pos;
        return unescapeJson(result);
        };

    auto readInt = [&]() -> int {
        skipWhitespace();
        std::string num;
        while (pos < content.size() && (std::isdigit(content[pos]) || content[pos] == '-')) {
            num += content[pos++];
        }
        return num.empty() ? 0 : std::stoi(num);
        };

    skipWhitespace();
    if (pos >= content.size() || content[pos] != '{') return;
    ++pos;

    skipWhitespace();
    std::string key = readString();
    key.erase(std::remove(key.begin(), key.end(), ' '), key.end());

    if (key != "contacts") return;

    skipWhitespace();
    if (pos >= content.size() || content[pos] != ':') return;
    ++pos;

    skipWhitespace();
    if (pos >= content.size() || content[pos] != '[') return;
    ++pos;

    while (pos < content.size()) {
        skipWhitespace();
        if (content[pos] == ']') break;
        if (content[pos] == ',') {
            ++pos;
            continue;
        }
        if (content[pos] != '{') break;
        ++pos;

        Contact contact;
        while (pos < content.size() && content[pos] != '}') {
            skipWhitespace();
            std::string fieldKey = readString();
            fieldKey.erase(std::remove(fieldKey.begin(), fieldKey.end(), ' '), fieldKey.end());

            skipWhitespace();
            if (pos < content.size() && content[pos] == ':') ++pos;
            skipWhitespace();

            if (fieldKey == "id") {
                contact.id = readInt();
                nextId = std::max(nextId, contact.id + 1);
            }
            else if (fieldKey == "firstName") {
                contact.firstName = readString();
            }
            else if (fieldKey == "lastName") {
                contact.lastName = readString();
            }
            else if (fieldKey == "middleName") {
                contact.middleName = readString();
            }
            else if (fieldKey == "address") {
                contact.address = readString();
            }
            else if (fieldKey == "birthYear") {
                contact.birthYear = readInt();
            }
            else if (fieldKey == "birthMonth") {
                contact.birthMonth = readInt();
            }
            else if (fieldKey == "birthDay") {
                contact.birthDay = readInt();
            }
            else if (fieldKey == "email") {
                contact.email = readString();
                contact.email.erase(std::remove(contact.email.begin(), contact.email.end(), ' '), contact.email.end());
            }
            else if (fieldKey == "phones") {
                skipWhitespace();
                if (pos < content.size() && content[pos] == '[') {
                    ++pos;
                    while (pos < content.size() && content[pos] != ']') {
                        skipWhitespace();
                        if (content[pos] == ',') {
                            ++pos;
                            continue;
                        }
                        if (content[pos] == '{') {
                            ++pos;
                            Phone phone;
                            while (pos < content.size() && content[pos] != '}') {
                                skipWhitespace();
                                std::string phoneKey = readString();
                                phoneKey.erase(std::remove(phoneKey.begin(), phoneKey.end(), ' '), phoneKey.end());

                                skipWhitespace();
                                if (pos < content.size() && content[pos] == ':') ++pos;
                                skipWhitespace();

                                if (phoneKey == "type") {
                                    phone.type = readString();
                                    phone.type.erase(std::remove(phone.type.begin(), phone.type.end(), ' '), phone.type.end());
                                }
                                else if (phoneKey == "number") {
                                    phone.number = readString();
                                    phone.number.erase(std::remove(phone.number.begin(), phone.number.end(), ' '), phone.number.end());
                                }

                                skipWhitespace();
                                if (pos < content.size() && content[pos] == ',') ++pos;
                            }
                            if (pos < content.size()) ++pos;
                            contact.phones.push_back(phone);
                        }
                        else {
                            std::string phoneNum = readString();
                            phoneNum.erase(std::remove(phoneNum.begin(), phoneNum.end(), ' '), phoneNum.end());
                            Phone phone;
                            phone.type = "work";
                            phone.number = phoneNum;
                            contact.phones.push_back(phone);
                        }
                    }
                    if (pos < content.size()) ++pos;
                }
            }

            skipWhitespace();
            if (pos < content.size() && content[pos] == ',') ++pos;
        }
        if (pos < content.size()) ++pos;

        contacts[contact.id] = contact;
    }
}

void FileContactRepository::saveToFile() {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    file << "{\n  \"contacts\": [\n";
    bool first = true;
    for (const auto& pair : contacts) {
        if (!first) file << ",\n";
        first = false;

        const Contact& c = pair.second;
        file << "    {\n"
            << "      \"id\": " << c.id << ",\n"
            << "      \"firstName\": \"" << escapeJson(c.firstName) << "\",\n"
            << "      \"lastName\": \"" << escapeJson(c.lastName) << "\",\n"
            << "      \"middleName\": \"" << escapeJson(c.middleName) << "\",\n"
            << "      \"address\": \"" << escapeJson(c.address) << "\",\n"
            << "      \"birthYear\": " << c.birthYear << ",\n"
            << "      \"birthMonth\": " << c.birthMonth << ",\n"
            << "      \"birthDay\": " << c.birthDay << ",\n"
            << "      \"email\": \"" << escapeJson(c.email) << "\",\n"
            << "      \"phones\": [\n";

        for (size_t i = 0; i < c.phones.size(); ++i) {
            file << "        {\"type\": \"" << escapeJson(c.phones[i].type)
                << "\", \"number\": \"" << escapeJson(c.phones[i].number) << "\"}";
            if (i + 1 < c.phones.size()) file << ",";
            file << "\n";
        }
        file << "      ]\n    }";
    }
    file << "\n  ]\n}\n";
    file.close();
}

void FileContactRepository::add(const Contact& contact) {
    Contact newContact = contact;
    newContact.id = nextId++;
    contacts[newContact.id] = newContact;
    saveToFile();
}

void FileContactRepository::remove(int id) {
    contacts.erase(id);
    saveToFile();
}

void FileContactRepository::update(const Contact& contact) {
    if (contacts.find(contact.id) != contacts.end()) {
        contacts[contact.id] = contact;
        saveToFile();
    }
}

Contact FileContactRepository::getById(int id) {
    auto it = contacts.find(id);
    if (it != contacts.end()) {
        return it->second;
    }
    return Contact();
}

std::vector<Contact> FileContactRepository::getAll() {
    std::vector<Contact> result;
    for (const auto& pair : contacts) {
        result.push_back(pair.second);
    }
    return result;
}

std::vector<Contact> FileContactRepository::search(const std::string& query) {
    std::vector<Contact> result;
    std::string lowerQuery = query;
    std::transform(lowerQuery.begin(), lowerQuery.end(), lowerQuery.begin(), ::tolower);

    for (const auto& pair : contacts) {
        const Contact& c = pair.second;
        std::string combined = c.firstName + " " + c.lastName + " " + c.middleName + " " + c.email;
        std::transform(combined.begin(), combined.end(), combined.begin(), ::tolower);

        if (combined.find(lowerQuery) != std::string::npos) {
            result.push_back(c);
        }
    }
    return result;
}