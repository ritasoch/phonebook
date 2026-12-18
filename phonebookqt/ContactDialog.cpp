#include "ContactDialog.h"
#include "ui_DialogContact.h"
#include "ContactValidator.h"

#include <QComboBox>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QPushButton>
#include <QMessageBox>

ContactDialog::ContactDialog(QWidget* parent)
    : QDialog(parent)
    , ui(new Ui::DialogContact)
{
    ui->setupUi(this);
    setWindowTitle("Contact");

    ui->phonesTable->setColumnCount(2);
    ui->phonesTable->setHorizontalHeaderLabels({ "Type", "Number" });
    ui->phonesTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->phonesTable->verticalHeader()->setVisible(false);
    ui->phonesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->phonesTable->setRowCount(0);

    connect(ui->addPhoneButton, &QPushButton::clicked, this, &ContactDialog::onAddPhone);
    connect(ui->removePhoneButton, &QPushButton::clicked, this, &ContactDialog::onRemovePhone);
}

ContactDialog::~ContactDialog()
{
    delete ui;
}

void ContactDialog::onAddPhone()
{
    int row = ui->phonesTable->rowCount();
    ui->phonesTable->insertRow(row);

    QComboBox* typeCombo = new QComboBox();
    typeCombo->addItems({ "work", "home", "service" });
    ui->phonesTable->setCellWidget(row, 0, typeCombo);

    QTableWidgetItem* numberItem = new QTableWidgetItem();
    ui->phonesTable->setItem(row, 1, numberItem);
}

void ContactDialog::onRemovePhone()
{
    int row = ui->phonesTable->currentRow();
    if (row < 0)
        row = ui->phonesTable->rowCount() - 1;
    if (row >= 0)
        ui->phonesTable->removeRow(row);
}

void ContactDialog::accept()
{
    QString firstName = ui->firstNameEdit->text().trimmed();
    QString lastName = ui->lastNameEdit->text().trimmed();
    QString email = ui->emailEdit->text().trimmed();

    if (firstName.isEmpty()) {
        QMessageBox::warning(this, "Error", "First name is required");
        ui->firstNameEdit->setFocus();
        return;
    }
    if (lastName.isEmpty()) {
        QMessageBox::warning(this, "Error", "Last name is required");
        ui->lastNameEdit->setFocus();
        return;
    }
    if (email.isEmpty()) {
        QMessageBox::warning(this, "Error", "Email is required");
        ui->emailEdit->setFocus();
        return;
    }

    if (!ContactValidator::validateName(firstName.toStdString())) {
        QMessageBox::warning(this, "Error", "Invalid first name");
        ui->firstNameEdit->setFocus();
        return;
    }
    if (!ContactValidator::validateName(lastName.toStdString())) {
        QMessageBox::warning(this, "Error", "Invalid last name");
        ui->lastNameEdit->setFocus();
        return;
    }

    QString middleName = ui->middleNameEdit->text().trimmed();
    if (!middleName.isEmpty() && !ContactValidator::validateName(middleName.toStdString())) {
        QMessageBox::warning(this, "Error", "Invalid middle name");
        ui->middleNameEdit->setFocus();
        return;
    }

    if (!ContactValidator::validateEmail(email.toStdString())) {
        QMessageBox::warning(this, "Error", "Invalid email format");
        ui->emailEdit->setFocus();
        return;
    }

    int y = ui->birthYearSpin->value();
    int m = ui->birthMonthSpin->value();
    int d = ui->birthDaySpin->value();
    if (y > 0 || m > 0 || d > 0) {
        if (!ContactValidator::validateDate(y, m, d)) {
            QMessageBox::warning(this, "Error", "Invalid birth date");
            return;
        }
    }

    if (ui->phonesTable->rowCount() == 0) {
        QMessageBox::warning(this, "Error", "At least one phone is required");
        return;
    }
    for (int r = 0; r < ui->phonesTable->rowCount(); ++r) {
        QTableWidgetItem* numItem = ui->phonesTable->item(r, 1);
        QString number = numItem ? numItem->text().trimmed() : "";
        if (number.isEmpty()) {
            QMessageBox::warning(this, "Error", "Phone number in row " + QString::number(r + 1) + " is empty");
            return;
        }
        if (!ContactValidator::validatePhone(number.toStdString())) {
            QMessageBox::warning(this, "Error", "Invalid phone format: " + number);
            return;
        }
    }

    QDialog::accept();
}

QString ContactDialog::getFirstName() const { return ui->firstNameEdit->text().trimmed(); }
QString ContactDialog::getLastName() const { return ui->lastNameEdit->text().trimmed(); }
QString ContactDialog::getMiddleName() const { return ui->middleNameEdit->text().trimmed(); }
QString ContactDialog::getAddress() const { return ui->addressEdit->text().trimmed(); }
QString ContactDialog::getEmail() const {
    return QString::fromStdString(ContactValidator::trimEmail(ui->emailEdit->text().trimmed().toStdString()));
}
int ContactDialog::getBirthYear() const { return ui->birthYearSpin->value(); }
int ContactDialog::getBirthMonth() const { return ui->birthMonthSpin->value(); }
int ContactDialog::getBirthDay() const { return ui->birthDaySpin->value(); }

std::vector<Phone> ContactDialog::getPhones() const
{
    std::vector<Phone> phones;
    for (int r = 0; r < ui->phonesTable->rowCount(); ++r) {
        Phone phone; 

        QComboBox* typeCombo = qobject_cast<QComboBox*>(ui->phonesTable->cellWidget(r, 0));
        if (typeCombo)
            phone.type = typeCombo->currentText().toStdString();

        QTableWidgetItem* numItem = ui->phonesTable->item(r, 1);
        if (numItem)
            phone.number = numItem->text().trimmed().toStdString();

        if (!phone.number.empty())
            phones.push_back(phone);
    }
    return phones;
}

void ContactDialog::setContactData(const QString& firstName, const QString& lastName,
    const QString& middleName, const QString& address,
    const QString& email, int birthYear, int birthMonth, int birthDay,
    const std::vector<Phone>& phones)
{
    ui->firstNameEdit->setText(firstName);
    ui->lastNameEdit->setText(lastName);
    ui->middleNameEdit->setText(middleName);
    ui->addressEdit->setText(address);
    ui->emailEdit->setText(email);
    ui->birthYearSpin->setValue(birthYear);
    ui->birthMonthSpin->setValue(birthMonth);
    ui->birthDaySpin->setValue(birthDay);

    ui->phonesTable->setRowCount(0);
    for (const auto& phone : phones) {
        int row = ui->phonesTable->rowCount();
        ui->phonesTable->insertRow(row);

        QComboBox* typeCombo = new QComboBox();
        typeCombo->addItems({ "work", "home", "service" });
        typeCombo->setCurrentText(QString::fromStdString(phone.type));
        ui->phonesTable->setCellWidget(row, 0, typeCombo);

        QTableWidgetItem* numberItem = new QTableWidgetItem(
            QString::fromStdString(phone.number));
        ui->phonesTable->setItem(row, 1, numberItem);
    }
}