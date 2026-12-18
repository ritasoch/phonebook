#ifndef PHONEBOOKQT_H
#define PHONEBOOKQT_H

#include <QMainWindow>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include "ContactService.h"

namespace Ui {
    class phonebookqtClass;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(ContactService& service, QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onAddContact();
    void onEditContact();
    void onDeleteContact();
    void onSearch(const QString& text);

private:
    void refreshTable();

    Ui::phonebookqtClass* ui;
    ContactService& service;
    QStandardItemModel* model;
    QSortFilterProxyModel* proxy;
};

#endif