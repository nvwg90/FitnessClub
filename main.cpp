#include "mainwindow.h"
#include "logindialog.h"
#include <QApplication>
#include <QSqlDatabase>
#include <QDebug>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("/Users/nastaverstak/Desktop/club.db");

    if (!db.open()) {
        QMessageBox::critical(nullptr, "Помилка", "Не вдалося підключити базу даних!");
        return -1;
    }

    qDebug() << "Підключено до бази даних!";

    QSqlQuery query(db);
    QString createTableQuery =
        "CREATE TABLE IF NOT EXISTS Users ("
        "ID_user INTEGER PRIMARY KEY AUTOINCREMENT, "
        "Login TEXT UNIQUE NOT NULL, "
        "Password TEXT NOT NULL, "
        "Role TEXT NOT NULL, "
        "ID_client INTEGER, "
        "FOREIGN KEY(ID_client) REFERENCES Clients(ID_client)"
        ");";
    query.exec(createTableQuery);

    if (query.exec(createTableQuery)) {
        qDebug() << "Таблиця Users готова до роботи.";

        query.exec("INSERT OR IGNORE INTO Users (Login, Password, Role) VALUES ('admin', 'admin', 'admin')");
    }

    LoginDialog loginWindow;
    if (loginWindow.exec() == QDialog::Accepted) {
        MainWindow w;
        w.show();
        return a.exec();
    } else {

        return 0;
    }
}