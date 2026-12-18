#ifndef FILE_CONTACT_REPOSITORY_H
#define FILE_CONTACT_REPOSITORY_H

#include "ContactRepository.h"
#include <fstream>
#include <map>

class FileContactRepository : public IContactRepository {
private:
    std::string filename;
    std::map<int, Contact> contacts;
    int nextId;

    void loadFromFile();
    void saveToFile();
    std::string escapeJson(const std::string& str);
    std::string unescapeJson(const std::string& str);

public:
    FileContactRepository(const std::string& filename = "contacts.json");

    void add(const Contact& contact) override;
    void remove(int id) override;
    void update(const Contact& contact) override;
    Contact getById(int id) override;
    std::vector<Contact> getAll() override;
    std::vector<Contact> search(const std::string& query) override;
};

#endif