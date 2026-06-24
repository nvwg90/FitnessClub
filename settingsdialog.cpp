#include "settingsdialog.h"
#include "ui_settingsdialog.h"
#include <QColorDialog>
#include <QMessageBox>
#include <QSettings>
#include <QColor>
#include <QApplication>

SettingsDialog::SettingsDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SettingsDialog)
{
    ui->setupUi(this);

    QSettings settings("MyClubApp", "FitnessCRM");
    QString currentTheme = settings.value("Theme", "Світла тема").toString();
    ui->themeComboBox->setCurrentText(currentTheme);
    this->setWindowTitle("Налаштування");

    accentColor = settings.value("AccentColor", "#7D6B9A").toString();

    connect(ui->themeComboBox, &QComboBox::currentTextChanged, this, &SettingsDialog::updateButtonColors);

    updateButtonColors();
}

SettingsDialog::~SettingsDialog() {
    delete ui;
}

void SettingsDialog::updateButtonColors() {
    QString currentTheme = ui->themeComboBox->currentText();

    QString bgColor     = (currentTheme == "Темна тема") ? "#1E1E2E" : "white";
    QString panelColor  = (currentTheme == "Темна тема") ? "#27273A" : "#F8F7FA";
    QString textColor   = (currentTheme == "Темна тема") ? "#EAE8F0" : "#4A4453";
    QString borderColor = (currentTheme == "Темна тема") ? "#3A3A50" : "#E5E3EB";

    this->setStyleSheet(QString(R"(
        QDialog { background-color: %2; border-radius: 12px; }

        QLabel { color: %3; font-size: 14px; font-weight: bold; margin-bottom: 5px; }

        QComboBox { color: %3; border: 1px solid %5; border-radius: 8px; padding: 8px; font-size: 14px; background-color: %4; }
        QComboBox:focus { border: 1px solid %1; background-color: %2; }
        QComboBox QAbstractItemView { background-color: %4; color: %3; selection-background-color: %1; }

        QPushButton {
            background-color: %1;
            color: white;
            border-radius: 8px;
            padding: 10px;
            font-weight: bold;
            font-size: 14px;
            border: none;
        }
        QPushButton:hover { background-color: #4A4453; }

    )").arg(accentColor, bgColor, textColor, panelColor, borderColor));
}

void SettingsDialog::on_btnColor_clicked() {
    QColor color = QColorDialog::getColor(QColor(accentColor), this, "Оберіть фірмовий колір");
    if (color.isValid()) {
        accentColor = color.name();
        updateButtonColors();
    }
}

void SettingsDialog::on_btnSave_clicked()
{
    QSettings settings("MyClubApp", "FitnessCRM");

    settings.setValue("Theme", ui->themeComboBox->currentText());
    settings.setValue("AccentColor", accentColor);

    QMessageBox::information(this, "Збережено", "Налаштування оновлено! Вони автоматично застосуються до нових вікон.");
    this->accept();
}