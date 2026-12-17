#include "ContactService.h"
#include "FileContactRepository.h"
#include <iostream>
#include <memory>
#include <windows.h>
#include <algorithm>

void printMenu() {
    std::cout << "\n=== Phonebook ===\n"
        << "1. Show all contacts\n"
        << "2. Add contact\n"
        << "3. Edit contact\n"
        << "4. Delete contact\n"
        << "5. Search contact\n"
        << "6. Sort contacts\n"
        << "0. Exit\n"
        << "Choose action: ";
}

int readInt(const std::string& prompt) {
    int value;
    std::cout << prompt;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid input. Try again: ";
    }
    std::cin.ignore(10000, '\n');
    return value;
}

std::string readString(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    auto repository = std::make_unique<FileContactRepository>("contacts.json");
    ContactService service(std::move(repository));

    int choice;
    do {
        printMenu();
        std::cin >> choice;
        std::cin.ignore(10000, '\n');

        switch (choice) {
        case 1: {
            auto contacts = service.getAllContacts();
            if (contacts.empty()) {
                std::cout << "Phonebook is empty.\n";
            }
            else {
                for (const auto& contact : contacts) {
                    std::cout << "\n" << contact.toString() << "\n";
                }
            }
            break;
        }
        case 2: {
            std::string firstName = readString("First name (required): ");
            std::string lastName = readString("Last name (required): ");
            std::string middleName = readString("Middle name (optional): ");
            std::string address = readString("Address (optional): ");

            int birthYear = readInt("Birth year (0 to skip): ");
            int birthMonth = 0, birthDay = 0;
            if (birthYear > 0) {
                birthMonth = readInt("Birth month: ");
                birthDay = readInt("Birth day: ");
            }

            std::string email = readString("Email (required): ");

            std::vector<Phone> phones;
            std::string phoneType;
            std::string phoneNumber;

            std::cout << "Enter phones (empty type to finish):\n";
            while (true) {
                std::cout << "  Type (work/home/service): ";
                std::getline(std::cin, phoneType);

                phoneType.erase(std::remove(phoneType.begin(), phoneType.end(), ' '), phoneType.end());

                if (phoneType.empty()) break;

                if (phoneType != "work" && phoneType != "home" && phoneType != "service") {
                    std::cout << "  Invalid type. Use: work, home, or service\n";
                    continue;
                }

                std::cout << "  Phone number: ";
                std::getline(std::cin, phoneNumber);
                phoneNumber.erase(std::remove(phoneNumber.begin(), phoneNumber.end(), ' '), phoneNumber.end());

                if (phoneNumber.empty()) {
                    std::cout << "  Phone number cannot be empty\n";
                    continue;
                }

                Phone phone;
                phone.type = phoneType;
                phone.number = phoneNumber;
                phones.push_back(phone);
            }

            std::string errorMsg;
            if (service.addContact(firstName, lastName, middleName, address,
                birthYear, birthMonth, birthDay, email, phones, errorMsg)) {
                std::cout << "Contact added successfully!\n";
            }
            else {
                std::cout << "Error: " << errorMsg << "\n";
            }
            break;
        }
        case 3: {
            int id = readInt("Contact ID to edit: ");
            Contact contact = service.getContact(id);
            if (contact.id == 0) {
                std::cout << "Contact not found.\n";
                break;
            }

            std::cout << "Current data:\n" << contact.toString() << "\n";
            std::cout << "Enter new values (Enter to keep):\n";

            std::string firstName = readString("First name [" + contact.firstName + "]: ");
            if (firstName.empty()) firstName = contact.firstName;

            std::string lastName = readString("Last name [" + contact.lastName + "]: ");
            if (lastName.empty()) lastName = contact.lastName;

            std::string middleName = readString("Middle name [" + contact.middleName + "]: ");
            if (middleName.empty()) middleName = contact.middleName;

            std::string address = readString("Address [" + contact.address + "]: ");
            if (address.empty()) address = contact.address;

            std::string yearStr = readString("Birth year [" + std::to_string(contact.birthYear) + "]: ");
            int birthYear = yearStr.empty() ? contact.birthYear : std::stoi(yearStr);

            int birthMonth = contact.birthMonth, birthDay = contact.birthDay;
            if (birthYear > 0) {
                std::string monthStr = readString("Birth month [" + std::to_string(contact.birthMonth) + "]: ");
                birthMonth = monthStr.empty() ? contact.birthMonth : std::stoi(monthStr);

                std::string dayStr = readString("Birth day [" + std::to_string(contact.birthDay) + "]: ");
                birthDay = dayStr.empty() ? contact.birthDay : std::stoi(dayStr);
            }

            std::string email = readString("Email [" + contact.email + "]: ");
            if (email.empty()) email = contact.email;

            std::vector<Phone> phones;
            std::string phoneType;
            std::string phoneNumber;

            std::cout << "Phones (empty type to finish):\n";
            while (true) {
                std::cout << "  Type (work/home/service): ";
                std::getline(std::cin, phoneType);

                phoneType.erase(std::remove(phoneType.begin(), phoneType.end(), ' '), phoneType.end());

                if (phoneType.empty()) break;

                if (phoneType != "work" && phoneType != "home" && phoneType != "service") {
                    std::cout << "  Invalid type. Use: work, home, or service\n";
                    continue;
                }

                std::cout << "  Phone number: ";
                std::getline(std::cin, phoneNumber);
                phoneNumber.erase(std::remove(phoneNumber.begin(), phoneNumber.end(), ' '), phoneNumber.end());

                if (phoneNumber.empty()) {
                    std::cout << "  Phone number cannot be empty\n";
                    continue;
                }

                Phone phone;
                phone.type = phoneType;
                phone.number = phoneNumber;
                phones.push_back(phone);
            }

            if (phones.empty()) phones = contact.phones;

            std::string errorMsg;
            if (service.updateContact(id, firstName, lastName, middleName, address,
                birthYear, birthMonth, birthDay, email, phones, errorMsg)) {
                std::cout << "Contact updated successfully!\n";
            }
            else {
                std::cout << "Error: " << errorMsg << "\n";
            }
            break;
        }
        case 4: {
            int id = readInt("Contact ID to delete: ");
            service.removeContact(id);
            std::cout << "Contact deleted.\n";
            break;
        }
        case 5: {
            std::string query = readString("Search query: ");
            auto results = service.searchContacts(query);
            if (results.empty()) {
                std::cout << "Nothing found.\n";
            }
            else {
                for (const auto& contact : results) {
                    std::cout << "\n" << contact.toString() << "\n";
                }
            }
            break;
        }
        case 6: {
            auto contacts = service.getAllContacts();
            if (contacts.empty()) {
                std::cout << "Phonebook is empty.\n";
                break;
            }

            std::cout << "Sort by:\n"
                << "1. Last Name\n"
                << "2. First Name\n"
                << "3. Email\n"
                << "4. Birth\n"
                << "Choose: ";
            int sortChoice;
            std::cin >> sortChoice;
            std::cin.ignore(10000, '\n');

            switch (sortChoice) {
            case 1:
                std::sort(contacts.begin(), contacts.end(), [](const Contact& a, const Contact& b) {
                    return a.lastName < b.lastName;
                    });
                break;
            case 2:
                std::sort(contacts.begin(), contacts.end(), [](const Contact& a, const Contact& b) {
                    return a.firstName < b.firstName;
                    });
                break;
            case 3:
                std::sort(contacts.begin(), contacts.end(), [](const Contact& a, const Contact& b) {
                    return a.email < b.email;
                    });
                break;
            case 4:
                std::sort(contacts.begin(), contacts.end(), [](const Contact& a, const Contact& b) {
                    if (a.birthYear != b.birthYear) return a.birthYear < b.birthYear;
                    if (a.birthMonth != b.birthMonth) return a.birthMonth < b.birthMonth;
                    return a.birthDay < b.birthDay;
                    });
                break;
            default:
                std::cout << "Invalid choice.\n";
                break;
            }

            std::cout << "\n--- Sorted Contacts ---\n";
            for (const auto& contact : contacts) {
                std::cout << "\n" << contact.toString() << "\n";
            }
            break;
        }
        case 0:
            std::cout << "Goodbye!\n";
            break;
        default:
            std::cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}