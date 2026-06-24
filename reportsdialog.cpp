#include "reportsdialog.h"
#include "ui_reportsdialog.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QSettings>

ReportsDialog::ReportsDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ReportsDialog)
{
    ui->setupUi(this);
    this->setWindowTitle("Звітність та Статистика");
    this->resize(600, 450);

    model = new QSqlQueryModel(this);
    ui->tableViewReports->setModel(model);
    ui->tableViewReports->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &ReportsDialog::updateProgress);

    QSettings settings("MyClubApp", "FitnessCRM");
    accentColor = settings.value("AccentColor", "#7D6B9A").toString();

    QString currentTheme = settings.value("Theme", "Світла тема").toString();

    QString bgColor      = (currentTheme == "Темна тема") ? "#1E1E2E" : "white";
    QString panelColor   = (currentTheme == "Темна тема") ? "#27273A" : "#F8F7FA";
    QString borderColor  = (currentTheme == "Темна тема") ? "#3A3A50" : "#E5E3EB";
    QString textColor    = (currentTheme == "Темна тема") ? "#EAE8F0" : "#333333";

    this->setStyleSheet(QString(R"(
        QDialog { background-color: %2; }

        QComboBox { border: 1px solid %4; border-radius: 6px; padding: 6px; font-size: 14px; background-color: %3; color: %5; }

        QPushButton { background-color: %1; color: white; border-radius: 6px; padding: 10px; font-weight: bold; font-size: 14px; border: none; }
        QPushButton:hover { background-color: %4; color: %1; border: 1px solid %1; }

        QTableView { border: 1px solid %4; background-color: %2; alternate-background-color: %3; color: %5; gridline-color: %4; }
        QHeaderView::section { background-color: %1; color: white; padding: 6px; font-weight: bold; border: none; }

        QProgressBar { border: 1px solid %4; border-radius: 5px; text-align: center; color: %5; font-weight: bold; background-color: %3; }
        QProgressBar::chunk { background-color: %1; border-radius: 5px; }
    )").arg(accentColor, bgColor, panelColor, borderColor, textColor));
    ui->tableViewReports->setAlternatingRowColors(true);
    ui->progressBar->hide();
}

ReportsDialog::~ReportsDialog() {
    delete ui;
}

void ReportsDialog::on_btnGenerate_clicked() {
    ui->btnGenerate->setEnabled(false);
    ui->comboReportType->setEnabled(false);

    progressValue = 0;
    ui->progressBar->setValue(0);
    ui->progressBar->show();
    timer->start(15);
}

void ReportsDialog::updateProgress() {
    progressValue += 2;
    ui->progressBar->setValue(progressValue);

    if (progressValue >= 100) {
        timer->stop();
        loadReportData();

        ui->btnGenerate->setEnabled(true);
        ui->comboReportType->setEnabled(true);
    }
}

void ReportsDialog::loadReportData() {
    int index = ui->comboReportType->currentIndex();
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);

    if (index == 0) {
        query.prepare("SELECT s.Name AS 'Напрямок', COUNT(b.ID_booking) AS 'Кількість клієнтів' "
                      "FROM Bookings b "
                      "JOIN Services s ON b.ID_service = s.ID_service "
                      "GROUP BY s.Name "
                      "ORDER BY COUNT(b.ID_booking) DESC");
    }
    else if (index == 1) {
        query.prepare("SELECT s.Name AS 'Напрямок', SUM(s.Price) AS 'Загальний прибуток (грн)' "
                      "FROM Bookings b "
                      "JOIN Services s ON b.ID_service = s.ID_service "
                      "GROUP BY s.Name "
                      "ORDER BY SUM(s.Price) DESC");
    }
    else if (index == 2) {
        query.prepare("SELECT c.FullName AS 'Клієнт', COUNT(b.ID_booking) AS 'Відвідано занять' "
                      "FROM Bookings b "
                      "JOIN Clients c ON b.ID_client = c.ID_client "
                      "GROUP BY c.FullName "
                      "ORDER BY COUNT(b.ID_booking) DESC "
                      "LIMIT 10");
    }

    if (query.exec()) {
        model->setQuery(std::move(query));
    } else {
        QMessageBox::critical(this, "Помилка SQL", query.lastError().text());
    }
}