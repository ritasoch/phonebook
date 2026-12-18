#ifndef CONTACTDIALOG_H
#define CONTACTDIALOG_H

#include <QDialog>
#include <QString>
#include <vector>
#include "Contact.h"

namespace Ui {
    class DialogContact;
}

class ContactDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ContactDialog(QWidget* parent = nullptr);
    ~ContactDialog();

    QString getFirstName() const;
    QString getLastName() const;
    QString getMiddleName() const;
    QString getAddress() const;
    QString getEmail() const;
    int getBirthYear() const;
    int getBirthMonth() const;
    int getBirthDay() const;
    std::vector<Phone> getPhones() const;

    void setContactData(const QString& firstName, const QString& lastName,
        const QString& middleName, const QString& address,
        const QString& email, int birthYear, int birthMonth, int birthDay,
        const std::vector<Phone>& phones);

protected:
    void accept() override;

private slots:
    void onAddPhone();
    void onRemovePhone();

private:
    Ui::DialogContact* ui;
};

#endif
