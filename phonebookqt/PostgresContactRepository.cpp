#include "PostgresContactRepository.h"
#include <QSqlQuery>
#include <QSqlRecord>
#include <QSqlError>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>

PostgresContactRepository::PostgresContactRepository(const QString& host,
    const QString& dbName,
    const QString& user,
    const QString& password)
{
    db = QSqlDatabase::addDatabase("QPSQL", "phonebook_conn");
    db.setHostName(host);
    db.setDatabaseName(dbName);
    db.setUserName(user);
    db.setPassword(password);

    if (!db.open()) {
        qWarning() << "PostgresContactRepository: cannot connect:" << db.lastError().text();
    }
    else {
        ensureTableExists();
    }
}

PostgresContactRepository::~PostgresContactRepository() {
    if (db.isOpen()) db.close();
}

bool PostgresContactRepository::ensureConnected() {
    if (!db.isOpen()) {
        qWarning() << "PostgresContactRepository: DB not connected";
    }
    return db.isOpen();
}

void PostgresContactRepository::ensureTableExists() {
    QSqlQuery q(db);
    q.exec(R"(
        CREATE TABLE IF NOT EXISTS contacts (
            id SERIAL PRIMARY KEY,
            first_name VARCHAR(100) NOT NULL,
            last_name VARCHAR(100) NOT NULL,
            middle_name VARCHAR(100),
            address TEXT,
            birth_year INTEGER,
            birth_month INTEGER,
            birth_day INTEGER,
            email VARCHAR(100) NOT NULL,
            phones TEXT
        )
    )");
    if (q.lastError().isValid())
        qWarning() << "ensureTableExists:" << q.lastError().text();
}

Contact PostgresContactRepository::rowToContact(const QSqlRecord& rec) {
    Contact c;
    c.id = rec.value("id").toInt();
    c.firstName = rec.value("first_name").toString().toStdString();
    c.lastName = rec.value("last_name").toString().toStdString();
    c.middleName = rec.value("middle_name").toString().toStdString();
    c.address = rec.value("address").toString().toStdString();
    c.birthYear = rec.value("birth_year").toInt();
    c.birthMonth = rec.value("birth_month").toInt();
    c.birthDay = rec.value("birth_day").toInt();
    c.email = rec.value("email").toString().toStdString();
    c.phones = phonesFromJson(rec.value("phones").toString());
    return c;
}

QString PostgresContactRepository::phonesToJson(const std::vector<Phone>& phones) {
    QJsonArray arr;
    for (const auto& p : phones) {
        QJsonObject o;
        o["type"] = QString::fromStdString(p.type);
        o["number"] = QString::fromStdString(p.number);
        arr.append(o);
    }
    return QJsonDocument(arr).toJson(QJsonDocument::Compact);
}

std::vector<Phone> PostgresContactRepository::phonesFromJson(const QString& json) {
    std::vector<Phone> result;
    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(json.toUtf8(), &err);
    if (err.error != QJsonParseError::NoError || !doc.isArray()) return result;
    for (const QJsonValue& v : doc.array()) {
        QJsonObject o = v.toObject();
        Phone p;
        p.type = o.value("type").toString().toStdString();
        p.number = o.value("number").toString().toStdString();
        result.push_back(p);
    }
    return result;
}

void PostgresContactRepository::add(const Contact& contact) {
    if (!ensureConnected()) return;
    QSqlQuery q(db);
    q.prepare(R"(
        INSERT INTO contacts
            (first_name, last_name, middle_name, address,
             birth_year, birth_month, birth_day, email, phones)
        VALUES
            (:fn, :ln, :mn, :addr, :by, :bm, :bd, :em, :ph)
        RETURNING id
    )");
    q.bindValue(":fn", QString::fromStdString(contact.firstName));
    q.bindValue(":ln", QString::fromStdString(contact.lastName));
    q.bindValue(":mn", QString::fromStdString(contact.middleName));
    q.bindValue(":addr", QString::fromStdString(contact.address));
    q.bindValue(":by", contact.birthYear);
    q.bindValue(":bm", contact.birthMonth);
    q.bindValue(":bd", contact.birthDay);
    q.bindValue(":em", QString::fromStdString(contact.email));
    q.bindValue(":ph", phonesToJson(contact.phones));

    if (!q.exec()) {
        qWarning() << "add failed:" << q.lastError().text();
    }
}

void PostgresContactRepository::remove(int id) {
    if (!ensureConnected()) return;
    QSqlQuery q(db);
    q.prepare("DELETE FROM contacts WHERE id = :id");
    q.bindValue(":id", id);
    if (!q.exec())
        qWarning() << "remove failed:" << q.lastError().text();
}

void PostgresContactRepository::update(const Contact& contact) {
    if (!ensureConnected()) return;
    QSqlQuery q(db);
    q.prepare(R"(
        UPDATE contacts SET
            first_name = :fn, last_name = :ln, middle_name = :mn,
            address = :addr,
            birth_year = :by, birth_month = :bm, birth_day = :bd,
            email = :em, phones = :ph
        WHERE id = :id
    )");
    q.bindValue(":fn", QString::fromStdString(contact.firstName));
    q.bindValue(":ln", QString::fromStdString(contact.lastName));
    q.bindValue(":mn", QString::fromStdString(contact.middleName));
    q.bindValue(":addr", QString::fromStdString(contact.address));
    q.bindValue(":by", contact.birthYear);
    q.bindValue(":bm", contact.birthMonth);
    q.bindValue(":bd", contact.birthDay);
    q.bindValue(":em", QString::fromStdString(contact.email));
    q.bindValue(":ph", phonesToJson(contact.phones));
    q.bindValue(":id", contact.id);

    if (!q.exec())
        qWarning() << "update failed:" << q.lastError().text();
}

Contact PostgresContactRepository::getById(int id) {
    if (!ensureConnected()) return Contact();
    QSqlQuery q(db);
    q.prepare("SELECT * FROM contacts WHERE id = :id");
    q.bindValue(":id", id);
    if (q.exec() && q.next())
        return rowToContact(q.record());
    return Contact();
}

std::vector<Contact> PostgresContactRepository::getAll() {
    std::vector<Contact> result;
    if (!ensureConnected()) return result;
    QSqlQuery q("SELECT * FROM contacts ORDER BY id", db);
    while (q.next())
        result.push_back(rowToContact(q.record()));
    return result;
}

std::vector<Contact> PostgresContactRepository::search(const std::string& query) {
    std::vector<Contact> result;
    if (!ensureConnected()) return result;
    QSqlQuery q(db);
    q.prepare(R"(
        SELECT * FROM contacts
        WHERE first_name ILIKE :q
           OR last_name ILIKE :q
           OR middle_name ILIKE :q
           OR email ILIKE :q
        ORDER BY id
    )");
    q.bindValue(":q", ("%" + QString::fromStdString(query) + "%"));
    if (q.exec()) {
        while (q.next())
            result.push_back(rowToContact(q.record()));
    }
    return result;
}