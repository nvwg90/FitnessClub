#include "logindialog.h"
#include "ui_logindialog.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>
#include <QSettings>
#include "registerdialog.h"

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LoginDialog)
{
    ui->setupUi(this);
    QSettings settings("MyClubApp", "FitnessCRM");
    QString accentColor = settings.value("AccentColor", "#7D6B9A").toString();

    QColor baseColor(accentColor);
    QString hoverColor = baseColor.darker(115).name();
    QString lightHover = baseColor.lighter(190).name();


    QString currentTheme = settings.value("Theme", "Світла тема").toString();

    QString bgColor      = (currentTheme == "Темна тема") ? "#1E1E2E" : "#F7F6FB";
    QString textColor    = (currentTheme == "Темна тема") ? "#EAE8F0" : "#333333";
    QString titleColor   = (currentTheme == "Темна тема") ? "#FFFFFF" : "#4A4453";
    QString inputBgColor = (currentTheme == "Темна тема") ? "#27273A" : "#FFFFFF";
    QString borderColor  = (currentTheme == "Темна тема") ? "#3A3A50" : "#E5E3EB";

    this->setStyleSheet(QString(R"(
        QDialog { background-color: %4; }

        QWidget { font-family: "Helvetica Neue", Helvetica, Arial, sans-serif; font-size: 14px; color: %5; }

        QLabel#titleLabel { font-size: 26px; font-weight: bold; color: %6; margin-bottom: 15px; }

        QLineEdit { background-color: %7; border: 2px solid %8; border-radius: 8px; padding: 8px 15px; color: %5; }
        QLineEdit:focus { border: 2px solid %1; }

        QPushButton { background-color: %1; color: white; border: none; border-radius: 8px; padding: 10px 20px; font-weight: bold; font-size: 14px; }
        QPushButton:hover { background-color: %2; }

        QPushButton#registerButton, QPushButton#cancelButton { background-color: transparent; color: %1; border: 2px solid %1; }
        QPushButton#registerButton:hover, QPushButton#cancelButton:hover { background-color: %3; }

    )").arg(accentColor, hoverColor, lightHover, bgColor, textColor, titleColor, inputBgColor, borderColor));
}

LoginDialog::~LoginDialog()
{
    delete ui;
}

void LoginDialog::on_pushButton_2_clicked()
{
    QString login = ui->loginEdit->text().trimmed();
    QString password = ui->passEdit->text();

    if (login.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Помилка введення", "Будь ласка, заповніть усі поля!");
        return;
    }

    QSqlQuery query;
    query.prepare("SELECT Role, ID_user FROM Users WHERE Login = :login AND Password = :password");
    query.bindValue(":login", login);
    query.bindValue(":password", password);

    if (query.exec()) {
        if (query.next()) {
            QString role = query.value("Role").toString();
            int userId = query.value("ID_user").toInt();

            QSettings settings("MyClubApp", "FitnessCRM");
            settings.setValue("CurrentUserRole", role);

            QMessageBox::information(this, "Успіх", "Ласкаво просимо! Ви увійшли як: " + role);

            this->accept();
        } else {
            QMessageBox::warning(this, "Помилка авторизації", "Невірний логін або пароль!");
        }
    } else {
        QMessageBox::critical(this, "Помилка бази даних", "Не вдалося виконати запит:\n" + query.lastError().text());
    }
}

void LoginDialog::on_registerButton_clicked()
{
    RegisterDialog regWindow;
    regWindow.exec();
}