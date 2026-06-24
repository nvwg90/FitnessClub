#include "trainersdialog.h"
#include "ui_trainersdialog.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QSettings>
#include <QColor>

TrainersDialog::TrainersDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::TrainersDialog)
{
    ui->setupUi(this);
    ui->comboService->addItems({"Йога", "Пілатес", "Стретчинг", "Фітнес"});
    this->setWindowTitle("Керування тренерами");
    this->resize(400, 300);

    model = new QSqlQueryModel(this);
    ui->tableViewTrainers->setModel(model);

    // Налаштування таблиці (розтягуємо і забороняємо редагування кліком)
    ui->tableViewTrainers->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableViewTrainers->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableViewTrainers->setEditTriggers(QAbstractItemView::NoEditTriggers);
    QSettings settings("MyClubApp", "FitnessCRM");
    QString accentColor = settings.value("AccentColor", "#7D6B9A").toString();
    QColor baseColor(accentColor);
    QString hoverColor = baseColor.darker(115).name();

    // 1. Читаємо поточну тему
    QString currentTheme = settings.value("Theme", "Світла тема").toString();

    // 2. Визначаємо динамічні кольори
    QString bgColor     = (currentTheme == "Темна тема") ? "#1E1E2E" : "white";      // %3: Фон вікна та таблиці
    QString inputBg     = (currentTheme == "Темна тема") ? "#27273A" : "white";      // %4: Фон поля вводу
    QString borderColor = (currentTheme == "Темна тема") ? "#3A3A50" : "#E5E3EB";    // %5: Рамки
    QString textColor   = (currentTheme == "Темна тема") ? "#EAE8F0" : "#333333";    // %6: Текст

    // 3. Застосовуємо стиль
    this->setStyleSheet(QString(R"(
        QDialog { background-color: %3; }

        QTableView { background-color: %3; color: %6; border: 1px solid %5; }
        QHeaderView::section { background-color: %1; color: white; padding: 5px; font-weight: bold; border: none; }

        /* Додано background-color та color, щоб текст читався у темній темі */
        QLineEdit { background-color: %4; color: %6; border: 1px solid %5; border-radius: 6px; padding: 8px; }
        QLineEdit:focus { border: 1px solid %1; background-color: %3; }

        QPushButton { background-color: %1; color: white; border: 1px solid transparent; border-radius: 6px; padding: 8px; font-weight: bold; }
        QPushButton:hover { background-color: %2; }

        /* Кнопка видалити залишається червоною! */
        QPushButton#btnDelete { background-color: #E74C3C; }
        QPushButton#btnDelete:hover { background-color: #C0392B; }
    )").arg(accentColor, hoverColor, bgColor, inputBg, borderColor, textColor));

    refreshTable();
}

TrainersDialog::~TrainersDialog() {
    delete ui;
}

void TrainersDialog::refreshTable() {
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);

    // Витягуємо тренерів з бази
    query.prepare("SELECT ID_trainer, FullName AS 'ПІБ Тренера' FROM Trainers");
    if (query.exec()) {
        model->setQuery(std::move(query));
        ui->tableViewTrainers->setColumnHidden(0, true); // Ховаємо ID_trainer
    }
}

void TrainersDialog::on_btnAdd_clicked() {
    QString name = ui->lineEditName->text().trimmed();
    QString serviceName = ui->comboService->currentText();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Введіть ім'я тренера!");
        return;
    }

    // 1. Визначаємо ціну-константу залежно від обраного напрямку
    double price = 0;
    if (serviceName == "Йога") price = 250;
    else if (serviceName == "Пілатес") price = 500;
    else if (serviceName == "Стретчинг") price = 300;
    else if (serviceName == "Фітнес") price = 200;

    // 2. Отримуємо доступ до бази і починаємо ТРАНЗАКЦІЮ
    QSqlDatabase db = QSqlDatabase::database();
    db.transaction(); // Заморожуємо базу: робимо все разом або нічого

    // 3. Запит №1: Створюємо тренера
    QSqlQuery queryTrainer(db);
    queryTrainer.prepare("INSERT INTO Trainers (FullName) VALUES (?)");
    queryTrainer.addBindValue(name);

    if (!queryTrainer.exec()) {
        db.rollback(); // Скасовуємо зміни, якщо помилка
        QMessageBox::critical(this, "Помилка", "Не вдалося створити тренера: " + queryTrainer.lastError().text());
        return;
    }

    // Отримуємо згенерований ID нового тренера
    int newTrainerId = queryTrainer.lastInsertId().toInt();

    // 4. Запит №2: Створюємо послугу і прив'язуємо до неї цього тренера
    QSqlQuery queryService(db);
    queryService.prepare("INSERT INTO Services (Name, Price, ID_trainer) VALUES (?, ?, ?)");
    queryService.addBindValue(serviceName);
    queryService.addBindValue(price);
    queryService.addBindValue(newTrainerId);

    if (!queryService.exec()) {
        db.rollback(); // Скасовуємо створення тренера, бо не вдалося створити послугу
        QMessageBox::critical(this, "Помилка", "Не вдалося прив'язати заняття: " + queryService.lastError().text());
        return;
    }

    // 5. Все пройшло ідеально — підтверджуємо транзакцію!
    db.commit();

    ui->lineEditName->clear(); // Очищаємо поле
    refreshTable(); // Оновлюємо таблицю на екрані

    QMessageBox::information(this, "Успіх", "Тренера успішно додано на напрямок " + serviceName + "!");
}

void TrainersDialog::on_btnDelete_clicked() {
    int row = ui->tableViewTrainers->currentIndex().row();
    if (row < 0) {
        QMessageBox::warning(this, "Увага", "Виберіть тренера для видалення!");
        return;
    }

    // Беремо схований ID тренера
    int trainerId = model->index(row, 0).data().toInt();

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Підтвердження",
                                                              "Ви впевнені, що хочете видалити цього тренера?",
                                                              QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        QSqlQuery query;
        query.prepare("DELETE FROM Trainers WHERE ID_trainer = ?");
        query.addBindValue(trainerId);

        if (query.exec()) {
            refreshTable();
        } else {
            QMessageBox::critical(this, "Помилка", "Не вдалося видалити: " + query.lastError().text());
        }
    }
}