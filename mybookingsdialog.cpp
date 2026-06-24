#include "mybookingsdialog.h"
#include "ui_mybookingsdialog.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QInputDialog>
#include <QHeaderView>
#include "trainersdialog.h"
#include "editbookingdialog.h"
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QSettings>
#include <QSettings>
#include <QColor>

MyBookingsDialog::MyBookingsDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MyBookingsDialog)
{
    ui->setupUi(this);
    this->setWindowTitle("Панель Адміністратора - Керування записами");
    this->resize(800, 500);

    model = new QSqlQueryModel(this);

    ui->tableView->setModel(model);

    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView->verticalHeader()->setVisible(false);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);

    QSettings settings("MyClubApp", "FitnessCRM");
    QString accentColor = settings.value("AccentColor", "#7D6B9A").toString();
    QColor baseColor(accentColor);
    QString hoverColor = baseColor.darker(115).name();

    QString currentTheme = settings.value("Theme", "Світла тема").toString();

    QString bgColor       = (currentTheme == "Темна тема") ? "#1E1E2E" : "white";
    QString panelColor    = (currentTheme == "Темна тема") ? "#27273A" : "#F8F7FA";
    QString borderColor   = (currentTheme == "Темна тема") ? "#3A3A50" : "#E5E3EB";
    QString textColor     = (currentTheme == "Темна тема") ? "#EAE8F0" : "#4A4453";
    QString tabHoverColor = (currentTheme == "Темна тема") ? "#3A3A50" : "#EAE8F0";

    this->setStyleSheet(QString(R"(
        QDialog { background-color: %3; }

        QLineEdit { border: 1px solid %5; border-radius: 8px; padding: 8px 12px; font-size: 14px; background-color: %4; color: %6; margin-bottom: 10px; }
        QLineEdit:focus { border: 1px solid %1; background-color: %3; }

        QTableView { background-color: %3; alternate-background-color: %4; border: 1px solid %5; color: %6; }
        QHeaderView::section { background-color: %1; color: white; padding: 8px; font-weight: bold; border: none; }

        QPushButton { background-color: %1; color: white; border: 1px solid transparent; border-radius: 8px; padding: 10px 20px; font-weight: bold; font-size: 14px; }
        QPushButton:hover { background-color: %2; }

        QPushButton#btnDelete { background-color: #E74C3C; }
        QPushButton#btnDelete:hover { background-color: #C0392B; }

        QToolTip {
           color: %6;
           background-color: %3;
           border: 1px solid %1;
           border-radius: 4px;
           padding: 5px;
           font-size: 13px;
        }

        QTabWidget::pane {
            border: 1px solid %5;
            border-radius: 8px;
            background: transparent;
            top: -1px;
        }

        QTabBar::tab {
            background: %4;
            color: %6;
            border: 1px solid %5;
            padding: 10px 25px;
            margin-right: 4px;
            border-top-left-radius: 8px;
            border-top-right-radius: 8px;
            font-size: 14px;
            font-weight: bold;
        }

        QTabBar::tab:selected {
            background: %1;
            color: white;
            border: 1px solid %1;
        }

        QTabBar::tab:hover:!selected {
            background: %7;
        }

        QLabel#csvTitle {
            color: %6;
            font-size: 16px;
            font-weight: bold;
            padding: 10px;
        }

        QFrame#iconsContainer {
            background-color: %3;
            border: 1px solid %5;
            border-radius: 16px;
            padding: 10px 20px;
        }
    )").arg(accentColor, hoverColor, bgColor, panelColor, borderColor, textColor, tabHoverColor));

    ui->tableView->setAlternatingRowColors(true);

    refreshTable();
}

MyBookingsDialog::~MyBookingsDialog() {
    delete ui;
}

void MyBookingsDialog::refreshTable(const QString &searchText) {
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);

    QString queryStr = "SELECT b.ID_booking, "
                       "b.BookingDate, "
                       "b.BookingTime, "
                       "c.FullName, "
                       "c.Phone, "
                       "s.Name "
                       "FROM Bookings b "
                       "LEFT JOIN Clients c ON b.ID_client = c.ID_client "
                       "LEFT JOIN Services s ON b.ID_service = s.ID_service ";

    if (!searchText.isEmpty()) {
        queryStr += "WHERE c.FullName LIKE ? ";
    }

    queryStr += "ORDER BY b.BookingDate DESC, b.BookingTime DESC";

    query.prepare(queryStr);

    if (!searchText.isEmpty()) {
        query.addBindValue("%" + searchText + "%");
    }

    if (!query.exec()) {
        QMessageBox::critical(this, "Помилка бази", query.lastError().text());
        return;
    }

    model->setQuery(std::move(query));

    QSettings settings("MyClubApp", "FitnessCRM");
    if (settings.value("Language", "Українська").toString() == "English") {
        model->setHeaderData(1, Qt::Horizontal, "Date");
        model->setHeaderData(2, Qt::Horizontal, "Time");
        model->setHeaderData(3, Qt::Horizontal, "Client");
        model->setHeaderData(4, Qt::Horizontal, "Phone");
        model->setHeaderData(5, Qt::Horizontal, "Service");
    } else {
        model->setHeaderData(1, Qt::Horizontal, "Дата");
        model->setHeaderData(2, Qt::Horizontal, "Час");
        model->setHeaderData(3, Qt::Horizontal, "Клієнт");
        model->setHeaderData(4, Qt::Horizontal, "Телефон");
        model->setHeaderData(5, Qt::Horizontal, "Заняття");
    }

    ui->tableView->setColumnHidden(0, true);
}

void MyBookingsDialog::on_btnDelete_clicked() {
    int row = ui->tableView->currentIndex().row();
    if (row < 0) {
        QMessageBox::warning(this, "Увага", "Спочатку виберіть запис для видалення!");
        return;
    }

    QModelIndex index = model->index(row, 0);
    int bookingId = index.data().toInt();

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Підтвердження", "Ви дійсно хочете назавжди видалити цей запис?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        QSqlQuery query;
        query.prepare("DELETE FROM Bookings WHERE ID_booking = ?");
        query.addBindValue(bookingId);

        if (query.exec()) {
            QMessageBox::information(this, "Успіх", "Запис успішно видалено!");
            refreshTable();
        } else {
            QMessageBox::critical(this, "Помилка", "Не вдалося видалити:\n" + query.lastError().text());
        }
    }
}


void MyBookingsDialog::on_btnEdit_clicked() {
    int row = ui->tableView->currentIndex().row();
    if (row < 0) {
        QMessageBox::warning(this, "Увага", "Спочатку виберіть запис для редагування!");
        return;
    }

    int bookingId = model->index(row, 0).data().toInt();
    QDate currentDate = model->index(row, 1).data().toDate();
    QString currentTime = model->index(row, 2).data().toString();
    QString clientName = model->index(row, 3).data().toString();
    QString serviceName = model->index(row, 5).data().toString();

    EditBookingDialog dlg(bookingId, clientName, serviceName, currentDate, currentTime, this);

    if (dlg.exec() == QDialog::Accepted) {
        refreshTable();
    }
}

void MyBookingsDialog::on_btnAddTrainer_clicked() {
    TrainersDialog dlg(this);
    dlg.exec();
}

void MyBookingsDialog::on_btnExport_clicked() {
    QString fileName = QFileDialog::getSaveFileName(this, "Експорт у CSV", "", "CSV Files (*.csv);;Text Files (*.txt)");

    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Помилка", "Не вдалося створити файл!");
        return;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);

    out << "Date,Time,Client,Phone,Service\n";

    int rows = model->rowCount();
    for (int i = 0; i < rows; ++i) {
        QString date = model->index(i, 1).data().toString();
        QString time = model->index(i, 2).data().toString();
        QString client = model->index(i, 3).data().toString();
        QString phone = model->index(i, 4).data().toString();
        QString service = model->index(i, 5).data().toString();

        out << date << "," << time << "," << client << "," << phone << "," << service << "\n";
    }

    file.close();
    QMessageBox::information(this, "Успіх", "Дані успішно експортовано!\nТепер ви можете відкрити цей файл в Excel.");
}


void MyBookingsDialog::on_btnImport_clicked() {
    QString fileName = QFileDialog::getOpenFileName(this, "Імпорт з CSV", "", "CSV Files (*.csv);;Text Files (*.txt)");

    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Помилка", "Не вдалося відкрити файл!");
        return;
    }

    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);
    QString header = in.readLine();

    int importedCount = 0;
    int errorCount = 0;
    QString lastError = "";

    QSqlDatabase db = QSqlDatabase::database();
    db.transaction();

    while (!in.atEnd()) {
        QString line = in.readLine();

        QString separator = line.contains(";") ? ";" : ",";
        QStringList fields = line.split(separator);

        if (fields.size() < 5) continue;

        QString date = fields[0].trimmed();
        QString time = fields[1].trimmed();
        QString clientName = fields[2].trimmed();
        QString phone = fields[3].trimmed();
        QString serviceName = fields[4].trimmed();

        QSqlQuery qClient(db);
        qClient.prepare("SELECT ID_client FROM Clients WHERE FullName = ? AND Phone = ?");
        qClient.addBindValue(clientName);
        qClient.addBindValue(phone);
        qClient.exec();

        int clientId = -1;
        if (qClient.next()) {
            clientId = qClient.value(0).toInt();
        } else {
            QSqlQuery qInsertClient(db);
            qInsertClient.prepare("INSERT INTO Clients (FullName, Phone) VALUES (?, ?)");
            qInsertClient.addBindValue(clientName);
            qInsertClient.addBindValue(phone);
            if (qInsertClient.exec()) {
                clientId = qInsertClient.lastInsertId().toInt();
            } else {
                lastError = "Помилка бази (Клієнт): " + qInsertClient.lastError().text();
                errorCount++;
                continue;
            }
        }

        QSqlQuery qService(db);
        qService.prepare("SELECT ID_service FROM Services WHERE Name = ? LIMIT 1");
        qService.addBindValue(serviceName);
        qService.exec();

        if (!qService.next()) {
            lastError = "В базі немає заняття з назвою: " + serviceName;
            errorCount++;
            continue;
        }
        int serviceId = qService.value(0).toInt();

        QSqlQuery qBooking(db);
        qBooking.prepare("INSERT INTO Bookings (ID_client, ID_service, BookingDate, BookingTime) VALUES (?, ?, ?, ?)");
        qBooking.addBindValue(clientId);
        qBooking.addBindValue(serviceId);
        qBooking.addBindValue(date);
        qBooking.addBindValue(time);

        if (qBooking.exec()) {
            importedCount++;
        } else {
            lastError = "База відхилила запис: " + qBooking.lastError().text();
            errorCount++;
        }
    }

    db.commit();
    file.close();
    refreshTable();

    if (errorCount > 0) {
        QMessageBox::warning(this, "Результат імпорту",
                             QString("Успішно додано: %1\nПропущено з помилкою: %2\n\nОстання помилка:\n%3")
                                 .arg(importedCount).arg(errorCount).arg(lastError));
    } else {
        QMessageBox::information(this, "Успіх",
                                 QString("Імпорт ідеально завершено!\nУспішно додано %1 нових записів.").arg(importedCount));
    }
}



void MyBookingsDialog::on_searchEdit_textChanged(const QString &text) {
    refreshTable(text);
}