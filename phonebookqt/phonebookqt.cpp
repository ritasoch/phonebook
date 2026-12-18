#include "phonebookqt.h"
#include "ui_phonebookqt.h"
#include "ContactDialog.h"
#include <QMessageBox>
#include <QHeaderView>

MainWindow::MainWindow(ContactService& service, QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::phonebookqtClass)
    , service(service)
{
    ui->setupUi(this);
    setWindowTitle("Phonebook");

    model = new QStandardItemModel(this);
    model->setColumnCount(8);
    model->setHorizontalHeaderLabels({
        "ID", "First Name", "Last Name", "Middle Name",
        "Address", "Birth Date", "Email", "Phones"
        });

    proxy = new QSortFilterProxyModel(this);
    proxy->setSourceModel(model);
    proxy->setFilterKeyColumn(-1);
    proxy->setFilterCaseSensitivity(Qt::CaseInsensitive);
    proxy = new QSortFilterProxyModel(this);
    proxy->setSourceModel(model);
    proxy->setFilterKeyColumn(-1);
    proxy->setFilterCaseSensitivity(Qt::CaseInsensitive);
    proxy->setSortRole(Qt::UserRole);


    ui->contactsTable->setModel(proxy);
    ui->contactsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->contactsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->contactsTable->setAlternatingRowColors(true);
    ui->contactsTable->setSortingEnabled(true);
    ui->contactsTable->hideColumn(0);

    ui->contactsTable->setWordWrap(true);
    ui->contactsTable->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);

    QHeaderView* header = ui->contactsTable->horizontalHeader();
    header->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(4, QHeaderView::Stretch);
    header->setSectionResizeMode(5, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(6, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(7, QHeaderView::ResizeToContents);
    header->setMinimumSectionSize(70);
    header->setStretchLastSection(true);

    setMinimumSize(600, 400);

    connect(ui->addButton, &QPushButton::clicked, this, &MainWindow::onAddContact);
    connect(ui->editButton, &QPushButton::clicked, this, &MainWindow::onEditContact);
    connect(ui->deleteButton, &QPushButton::clicked, this, &MainWindow::onDeleteContact);
    connect(ui->searchEdit, &QLineEdit::textChanged, this, &MainWindow::onSearch);

    refreshTable();
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::refreshTable() {
    ui->contactsTable->setSortingEnabled(false);
    model->removeRows(0, model->rowCount());

    auto contacts = service.getAllContacts();
    for (const auto& c : contacts) {
        QString dateStr;
        if (c.birthYear > 0 && c.birthMonth > 0 && c.birthDay > 0) {
            dateStr = QString("%1-%2-%3")
                .arg(c.birthYear, 4, 10, QChar('0'))
                .arg(c.birthMonth, 2, 10, QChar('0'))
                .arg(c.birthDay, 2, 10, QChar('0'));
        }

        QStringList phoneList;
        QString phoneSortKey;
        for (const auto& p : c.phones) {
            QString numStr = QString::fromStdString(p.number);
            phoneList << QString("%1 (%2)").arg(numStr, QString::fromStdString(p.type));

            if (phoneSortKey.isEmpty()) {
                for (QChar ch : numStr) {
                    if (ch.isDigit()) phoneSortKey += ch;
                }
                if (phoneSortKey.startsWith('8') && phoneSortKey.length() == 11) {
                    phoneSortKey[0] = '7';
                }
            }
        }

        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(c.id))
            << new QStandardItem(QString::fromStdString(c.firstName))
            << new QStandardItem(QString::fromStdString(c.lastName))
            << new QStandardItem(QString::fromStdString(c.middleName))
            << new QStandardItem(QString::fromStdString(c.address))
            << new QStandardItem(dateStr)
            << new QStandardItem(QString::fromStdString(c.email))
            << new QStandardItem(phoneList.join("; "));

        for (int i = 0; i < row.size(); ++i) {
            if (i == 7) {
                row[i]->setData(phoneSortKey, Qt::UserRole);
            }
            else {
                row[i]->setData(row[i]->text(), Qt::UserRole);
            }
        }
        model->appendRow(row);
    }
    ui->contactsTable->setSortingEnabled(true);
}

void MainWindow::onAddContact() {
    ContactDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted) return;

    std::string errorMsg;
    if (service.addContact(
        dialog.getFirstName().toStdString(),
        dialog.getLastName().toStdString(),
        dialog.getMiddleName().toStdString(),
        dialog.getAddress().toStdString(),
        dialog.getBirthYear(),
        dialog.getBirthMonth(),
        dialog.getBirthDay(),
        dialog.getEmail().toStdString(),
        dialog.getPhones(),
        errorMsg)) {
        refreshTable();
    }
    else {
        QMessageBox::critical(this, "Error", QString::fromStdString(errorMsg));
    }
}

void MainWindow::onEditContact() {
    QModelIndex idx = ui->contactsTable->currentIndex();
    if (!idx.isValid()) {
        QMessageBox::warning(this, "Warning", "Select a contact first.");
        return;
    }
    QModelIndex src = proxy->mapToSource(idx);
    int id = model->item(src.row(), 0)->text().toInt();

    Contact c = service.getContact(id);
    if (c.id == 0) {
        QMessageBox::warning(this, "Warning", "Contact not found.");
        return;
    }

    ContactDialog dialog(this);
    dialog.setContactData(
        QString::fromStdString(c.firstName),
        QString::fromStdString(c.lastName),
        QString::fromStdString(c.middleName),
        QString::fromStdString(c.address),
        QString::fromStdString(c.email),
        c.birthYear, c.birthMonth, c.birthDay,
        c.phones);

    if (dialog.exec() != QDialog::Accepted) return;

    std::string errorMsg;
    if (service.updateContact(
        id,
        dialog.getFirstName().toStdString(),
        dialog.getLastName().toStdString(),
        dialog.getMiddleName().toStdString(),
        dialog.getAddress().toStdString(),
        dialog.getBirthYear(),
        dialog.getBirthMonth(),
        dialog.getBirthDay(),
        dialog.getEmail().toStdString(),
        dialog.getPhones(),
        errorMsg)) {
        refreshTable();
    }
    else {
        QMessageBox::critical(this, "Error", QString::fromStdString(errorMsg));
    }
}

void MainWindow::onDeleteContact() {
    QModelIndex idx = ui->contactsTable->currentIndex();
    if (!idx.isValid()) {
        QMessageBox::warning(this, "Warning", "Select a contact first.");
        return;
    }
    if (QMessageBox::question(this, "Confirm", "Delete this contact?")
        != QMessageBox::Yes) return;

    int id = model->item(proxy->mapToSource(idx).row(), 0)->text().toInt();
    service.removeContact(id);
    refreshTable();
}

void MainWindow::onSearch(const QString& text) {
    proxy->setFilterFixedString(text);
}