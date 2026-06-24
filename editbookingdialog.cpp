#include "editbookingdialog.h"
#include "ui_editbookingdialog.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QSettings>
#include <QColor>

EditBookingDialog::EditBookingDialog(int bookingId, QString clientName, QString serviceName, QDate currentDate, QString currentTime, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::EditBookingDialog),
    currentBookingId(bookingId)
{
    ui->setupUi(this);
    this->setWindowTitle("Редагування запису");
    this->resize(350, 250);

    ui->lineEditClient->setText(clientName);
    ui->lineEditClient->setReadOnly(true);

    ui->dateEdit->setDate(currentDate);
    ui->dateEdit->setMinimumDate(QDate::currentDate());

    ui->timeEdit->setTime(QTime::fromString(currentTime, "HH:mm"));

    QSettings settings("MyClubApp", "FitnessCRM");
    QString accentColor = settings.value("AccentColor", "#7D6B9A").toString();
    QColor baseColor(accentColor);
    QString hoverColor = baseColor.darker(115).name();

    QString svgColor = accentColor;
    svgColor.replace("#", "%23");


    QString currentTheme = settings.value("Theme", "Світла тема").toString();

    QString bgColor      = (currentTheme == "Темна тема") ? "#1E1E2E" : "white";
    QString panelColor   = (currentTheme == "Темна тема") ? "#27273A" : "#F8F7FA";
    QString borderColor  = (currentTheme == "Темна тема") ? "#3A3A50" : "#E5E3EB";
    QString textColor    = (currentTheme == "Темна тема") ? "#EAE8F0" : "#333333";
    QString readOnlyBg   = (currentTheme == "Темна тема") ? "#181825" : "#EAE8F0";
    QString cancelBg     = (currentTheme == "Темна тема") ? "#45475A" : "#cccccc";

    QString dynamicSvgColor = (currentTheme == "Темна тема") ? "%23EAE8F0" : "%234A4453";

    this->setStyleSheet(QString(R"(
        QDialog { background-color: %4; }
        QLabel { color: %7; font-size: 14px; font-weight: 500; }


        QLineEdit, QDateEdit, QTimeEdit {
            border: 1px solid %6; border-radius: 8px;
            padding: 4px 10px; min-height: 28px; font-size: 14px;
            color: %7; background-color: %5;
        }
        QLineEdit:focus, QDateEdit:focus, QTimeEdit:focus { border: 1px solid %1; background-color: %4; }

        QLineEdit[readOnly="true"] { background-color: %8; color: %7; border: 1px solid %6; }

        QPushButton {
            background-color: %1; color: white;
            border: 1px solid transparent;
            border-radius: 8px; padding: 10px; font-weight: bold; font-size: 14px;
        }
        QPushButton:hover { background-color: %2; }

        QPushButton#btnCancel { background-color: %9; color: %7; }
        QPushButton#btnCancel:hover { background-color: %6; }

        QDateEdit::drop-down, QTimeEdit::up-button, QTimeEdit::down-button {
            border-left: 1px solid %6; width: 28px; background: transparent;
        }

        QDateEdit::down-arrow, QTimeEdit::down-arrow {
            image: url("data:image/svg+xml;utf8,<svg xmlns='http://www.w3.org/2000/svg' width='14' height='14' viewBox='0 0 24 24' fill='none' stroke='%3' stroke-width='2' stroke-linecap='round' stroke-linejoin='round'><polyline points='6 9 12 15 18 9'></polyline></svg>");
        }
        QTimeEdit::up-arrow {
            image: url("data:image/svg+xml;utf8,<svg xmlns='http://www.w3.org/2000/svg' width='14' height='14' viewBox='0 0 24 24' fill='none' stroke='%3' stroke-width='2' stroke-linecap='round' stroke-linejoin='round'><polyline points='18 15 12 9 6 15'></polyline></svg>");
        }
    )").arg(accentColor, hoverColor, dynamicSvgColor, bgColor, panelColor, borderColor, textColor, readOnlyBg, cancelBg));
}

EditBookingDialog::~EditBookingDialog() {
    delete ui;
}

void EditBookingDialog::on_btnSave_clicked() {
    QSqlQuery query;
    query.prepare("UPDATE Bookings SET BookingDate = ?, BookingTime = ? WHERE ID_booking = ?");
    query.addBindValue(ui->dateEdit->date().toString("yyyy-MM-dd"));
    query.addBindValue(ui->timeEdit->time().toString("HH:mm"));
    query.addBindValue(currentBookingId);

    if (query.exec()) {
        QMessageBox::information(this, "Успіх", "Запис успішно перенесено!");
        this->accept();
    } else {
        QMessageBox::critical(this, "Помилка", "Не вдалося оновити запис:\n" + query.lastError().text());
    }
}

void EditBookingDialog::on_btnCancel_clicked() {
    this->reject();
}