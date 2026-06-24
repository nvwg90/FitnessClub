#include "registerdialog.h"
#include "ui_registerdialog.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QSettings>

RegisterDialog::RegisterDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RegisterDialog)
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

        QPushButton { background-color: transparent; color: %1; border: 2px solid %1; border-radius: 8px; padding: 10px 20px; font-weight: bold; font-size: 14px; }
        QPushButton:hover { background-color: %3; }

        QPushButton#confirmRegButton { background-color: %1; color: white; border: none; }
        QPushButton#confirmRegButton:hover { background-color: %2; }
    )").arg(accentColor, hoverColor, lightHover, bgColor, textColor, titleColor, inputBgColor, borderColor));
}

RegisterDialog::~RegisterDialog()
{
    delete ui;
}

void RegisterDialog::on_cancelButton_clicked()
{
    this->close();
}


void RegisterDialog::on_confirmRegButton_clicked()
{
    QString login = ui->loginEdit->text().trimmed();
    QString password = ui->passEdit->text();
    QString confirmPassword = ui->confirmPassEdit->text();

    if (login.isEmpty() || password.isEmpty() || confirmPassword.isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Будь ласка, заповніть усі поля!");
        return;
    }

    if (password != confirmPassword) {
        QMessageBox::warning(this, "Помилка", "Паролі не співпадають!");
        return;
    }

    QSqlQuery query;
    query.prepare("INSERT INTO Users (Login, Password, Role) VALUES (:login, :password, 'client')");

    query.bindValue(":login", login);
    query.bindValue(":password", password);

    if (query.exec()) {
        QMessageBox::information(this, "Успіх", "Ви успішно зареєструвалися! Тепер ви можете увійти.");
        this->accept();
    } else {
        if (query.lastError().text().contains("UNIQUE")) {
            QMessageBox::warning(this, "Помилка", "Користувач з таким логіном вже існує! Придумайте інший.");
        } else {
            QMessageBox::critical(this, "Помилка бази даних", "Не вдалося зареєструвати користувача:\n" + query.lastError().text());
        }
    }
}

