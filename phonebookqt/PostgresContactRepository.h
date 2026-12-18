#ifndef POSTGRES_CONTACT_REPOSITORY_H
#define POSTGRES_CONTACT_REPOSITORY_H

#include "ContactRepository.h"
#include <QSqlDatabase>
#include <QString>

class PostgresContactRepository : public IContactRepository {
private:
    QSqlDatabase db;

    bool ensureConnected();
    void ensureTableExists();
    Contact rowToContact(const QSqlRecord& rec);
    QString phonesToJson(const std::vector<Phone>& phones);
    std::vector<Phone> phonesFromJson(const QString& json);

public:
    PostgresContactRepository(const QString& host = "localhost",
        const QString& dbName = "phonebook",
        const QString& user = "postgres",
        const QString& password = "123");
    ~PostgresContactRepository() override;

    void add(const Contact& contact) override;
    void remove(int id) override;
    void update(const Contact& contact) override;
    Contact getById(int id) override;
    std::vector<Contact> getAll() override;
    std::vector<Contact> search(const std::string& query) override;
};

#endif