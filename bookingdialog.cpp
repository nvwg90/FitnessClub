#include "bookingdialog.h"
#include "ui_bookingdialog.h"
#include <QMessageBox>
#include <QVBoxLayout>
#include <QDate>
#include <QSettings>

BookingDialog::BookingDialog(QString serviceName, QStringList times, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::BookingDialog)
{
    ui->setupUi(this);
    QSettings settings("MyClubApp", "FitnessCRM");
    QString accentColor = settings.value("AccentColor", "#7D6B9A").toString();

    QString svgColor = accentColor;
    svgColor.replace("#", "%23");

    QColor baseColor(accentColor);
    QString hoverColor = baseColor.darker(115).name();

    QString currentTheme = settings.value("Theme", "Світла тема").toString();

    QString bgColor     = (currentTheme == "Темна тема") ? "#1E1E2E" : "white";
    QString panelColor  = (currentTheme == "Темна тема") ? "#27273A" : "#F8F7FA";
    QString borderColor = (currentTheme == "Темна тема") ? "#3A3A50" : "#E5E3EB";
    QString textColor   = (currentTheme == "Темна тема") ? "#EAE8F0" : "#333333";

    QString dynamicSvgColor = (currentTheme == "Темна тема") ? "%23EAE8F0" : "%23333333";


    this->setStyleSheet(QString(R"(
        QDialog { background-color: %4; }

        QLineEdit, QDateEdit, QTextEdit { border: 1px solid %6; border-radius: 8px; padding: 10px 15px; font-size: 14px; color: %7; background-color: %5; }

        QLineEdit:focus, QDateEdit:focus, QTextEdit:focus { border: 1px solid %1; background-color: %4; }

        QDateEdit::drop-down { subcontrol-origin: padding; subcontrol-position: top right; width: 35px; border-left: 1px solid %6; }
        QDateEdit::down-arrow { image: url("data:image/svg+xml;utf8,<svg xmlns='http://www.w3.org/2000/svg' width='16' height='16' viewBox='0 0 24 24' fill='none' stroke='%2' stroke-width='2' stroke-linecap='round' stroke-linejoin='round'><polyline points='6 9 12 15 18 9'></polyline></svg>"); }

        QPushButton#confirmButton { background-color: %1; color: white; border-radius: 10px; padding: 14px; font-weight: bold; font-size: 14px; border: none; }
        QPushButton#confirmButton:hover { background-color: %3; }

        QGroupBox#timeGroup { border: none; }
        QRadioButton { font-size: 15px; color: %7; spacing: 10px; }
        QRadioButton::indicator { width: 18px; height: 18px; border-radius: 10px; border: 2px solid %6; background-color: %4; }
        QRadioButton::indicator:checked { border: 2px solid %1; background-color: %1; image: none; }
        QRadioButton::indicator:unchecked:hover { border: 2px solid %1; }

        QCheckBox { font-size: 14px; color: %7; spacing: 8px; }
        QCheckBox::indicator { width: 20px; height: 20px; border-radius: 6px; border: 1px solid %6; background-color: %4; }
        QCheckBox::indicator:checked { background-color: %1; border: 1px solid %1; image: url("data:image/svg+xml;utf8,<svg xmlns='http://www.w3.org/2000/svg' width='16' height='16' viewBox='0 0 24 24' fill='none' stroke='white' stroke-width='4' stroke-linecap='round' stroke-linejoin='round'><polyline points='20 6 9 17 4 12'></polyline></svg>"); }
        QCheckBox::indicator:unchecked:hover { border: 1px solid %1; }

        QSpinBox { border: 1px solid %6; border-radius: 8px; padding: 2px 10px; min-height: 28px; font-size: 14px; color: %7; background-color: %5; }
        QSpinBox:focus { border: 1px solid %1; background-color: %4; }
        QSpinBox::up-button { subcontrol-origin: border; subcontrol-position: top right; width: 24px; border-left: 1px solid %6; background: transparent; border-top-right-radius: 8px; }
        QSpinBox::down-button { subcontrol-origin: border; subcontrol-position: bottom right; width: 24px; border-left: 1px solid %6; background: transparent; border-bottom-right-radius: 8px; }
        QSpinBox::up-button:hover, QSpinBox::down-button:hover { background-color: %5; }
        QSpinBox::up-arrow { image: url("data:image/svg+xml;utf8,<svg xmlns='http://www.w3.org/2000/svg' width='12' height='12' viewBox='0 0 24 24' fill='none' stroke='%2' stroke-width='3' stroke-linecap='round' stroke-linejoin='round'><polyline points='18 15 12 9 6 15'></polyline></svg>"); }
        QSpinBox::down-arrow { image: url("data:image/svg+xml;utf8,<svg xmlns='http://www.w3.org/2000/svg' width='12' height='12' viewBox='0 0 24 24' fill='none' stroke='%2' stroke-width='3' stroke-linecap='round' stroke-linejoin='round'><polyline points='6 9 12 15 18 9'></polyline></svg>"); }
    )").arg(accentColor, dynamicSvgColor, hoverColor, bgColor, panelColor, borderColor, textColor));

    ui->dateEdit->setDate(QDate::currentDate());


    ui->dateEdit->setMinimumDate(QDate::currentDate());
    ui->spinBoxEquipment->setVisible(false);
    ui->labelQuantity->setVisible(false);

    if (serviceName != "Фітнес") {
        ui->optionsCheck->setVisible(false);
    }

    connect(ui->optionsCheck, &QCheckBox::toggled, ui->spinBoxEquipment, &QSpinBox::setVisible);
    connect(ui->optionsCheck, &QCheckBox::toggled, ui->labelQuantity, &QLabel::setVisible);

    this->setWindowTitle("Запис на " + serviceName);

    QVBoxLayout* groupLayout = new QVBoxLayout(ui->timeGroup);
    groupLayout->setContentsMargins(0, 0, 0, 0);
    groupLayout->setSpacing(10);

    for (const QString& time : times) {
        QRadioButton* rb = new QRadioButton(time);
        groupLayout->addWidget(rb);
        timeButtons.push_back(rb);
    }

    if (!timeButtons.empty()) {
        timeButtons[0]->setChecked(true);
    }

    if (serviceName.contains("Йога", Qt::CaseInsensitive)) {
        ui->optionsCheck->setText("Потрібен килимок");
        ui->optionsCheck->show();
    } else if (serviceName.contains("Пілатес", Qt::CaseInsensitive)) {
        ui->optionsCheck->setText("Потрібні ремені");
        ui->optionsCheck->show();
    } else if (serviceName.contains("Фітнес", Qt::CaseInsensitive)) {
        ui->optionsCheck->setText("Потрібні гантелі");
        ui->optionsCheck->show();
    }
    else if (serviceName.contains("Стретчинг", Qt::CaseInsensitive)) {
            ui->optionsCheck->setText("Потрібний інвентар");
            ui->optionsCheck->show();
    }
}

BookingDialog::~BookingDialog() { delete ui; }

void BookingDialog::on_confirmButton_clicked() {
    if (ui->nameEdit->text().trimmed().isEmpty() || ui->phoneEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Будь ласка, введіть ім'я та номер телефону!");
        return;
    }
    this->accept();
}

QString BookingDialog::getClientName() const { return ui->nameEdit->text().trimmed(); }
QString BookingDialog::getClientPhone() const { return ui->phoneEdit->text().trimmed(); }
QString BookingDialog::getSelectedDate() const { return ui->dateEdit->date().toString("yyyy-MM-dd"); }
bool BookingDialog::needsEquipment() const { return ui->optionsCheck->isChecked(); }


QString BookingDialog::getSelectedTime() const {
    for (auto rb : timeButtons) {
        if (rb->isChecked()) return rb->text();
    }
    return "";
}