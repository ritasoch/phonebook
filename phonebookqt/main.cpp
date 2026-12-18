#include "phonebookqt.h"
#include "ContactService.h"
#include "FileContactRepository.h"
#include "PostgresContactRepository.h"

#include <QApplication>
#include <QMessageBox>
#include <memory>

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);
    QString mode = "file";
    for (int i = 1; i < argc; ++i) {
        if (QString(argv[i]) == "--db=postgres") mode = "postgres";
    }

    std::unique_ptr<IContactRepository> repo;
    if (mode == "postgres") {
        repo = std::make_unique<PostgresContactRepository>();
    }
    else {
        repo = std::make_unique<FileContactRepository>("contacts.json");
    }

    ContactService service(std::move(repo));

    MainWindow w(service);
    w.show();
    return a.exec();
}