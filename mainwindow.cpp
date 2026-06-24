#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QPixmap>
#include <QMessageBox>
#include <QComboBox>
#include <QVBoxLayout>
#include <QSqlQuery>
#include <QSqlError>
#include <QSettings>
#include <QListWidget>
#include <QApplication>
#include <QToolBar>
#include "bookingdialog.h"
#include "mybookingsdialog.h"
#include "settingsdialog.h"
#include "reportsdialog.h"
#include "logindialog.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QToolBar *toolBar = new QToolBar("Головна панель", this);
    toolBar->setMovable(false);

    toolBar->setStyleSheet("QToolBar { background: transparent; border: none; }");

    this->addToolBar(Qt::TopToolBarArea, toolBar);

    QWidget *spacer = new QWidget(this);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    toolBar->addWidget(spacer);

    toolBar->addWidget(ui->btnMusic);

    QWidget *rightMargin = new QWidget(this);
    rightMargin->setFixedWidth(20);
    toolBar->addWidget(rightMargin);

    audioPlayer = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    audioPlayer->setAudioOutput(audioOutput);

    audioPlayer->setSource(QUrl("qrc:/background.mp3"));

    audioOutput->setVolume(0.3);

    audioPlayer->setLoops(QMediaPlayer::Infinite);

    audioPlayer->play();
    isMusicPlaying = true;
    ui->btnMusic->setText("🔊");



    connect(ui->btnMusic, &QPushButton::clicked, this, [=]() {
        if (isMusicPlaying) {
            audioPlayer->pause();
            isMusicPlaying = false;
            ui->btnMusic->setText("🔇");
        } else {
            audioPlayer->play();
            isMusicPlaying = true;
            ui->btnMusic->setText("🔊");
        }
    });


    QWidget* scrollWidget = new QWidget();
    gridLayout = new QGridLayout(scrollWidget);
    scrollWidget->setObjectName("scrollAreaWidgetContents");
    gridLayout->setSpacing(20);
    gridLayout->setContentsMargins(20, 20, 20, 20);
    ui->scrollArea->setWidgetResizable(true);
    ui->scrollArea->setWidget(scrollWidget);

    QSettings settings("MyClubApp", "FitnessCRM");
    QString role = settings.value("CurrentUserRole").toString();

    if (role == "admin") {
        ui->action->setVisible(true);   // Показуємо меню адміна
        ui->action_4->setVisible(true); // Показуємо звіти
    } else {
        ui->action->setVisible(false);  // Ховаємо від клієнта
        ui->action_4->setVisible(false);
    }

    loadCards();

    connect(ui->action, &QAction::triggered, this, [=]() {
        MyBookingsDialog adminPanel(this);
        adminPanel.exec();
        loadCards(); // Оновлюємо картки після закриття адмінки
    });

    connect(ui->action_2, &QAction::triggered, this, [=]() {
        QSettings s("MyClubApp", "FitnessCRM");
        QString currentTheme = s.value("Theme", "Світла тема").toString();
        QString accentColor  = s.value("AccentColor", "#7D6B9A").toString();

        QString bgColor      = (currentTheme == "Темна тема") ? "#1E1E2E" : "white";
        QString panelColor   = (currentTheme == "Темна тема") ? "#27273A" : "#F8F7FA";
        QString textColor    = (currentTheme == "Темна тема") ? "#EAE8F0" : "#4A4453";
        QString subTextColor = (currentTheme == "Темна тема") ? "#A6A6C3" : "#666";
        QString borderColor  = (currentTheme == "Темна тема") ? "#3A3A50" : "#E5E3EB";

        QDialog dialog(this);
        dialog.setWindowTitle("Про програму");
        dialog.resize(450, 350);
        dialog.setStyleSheet(QString("QDialog { background-color: %1; }").arg(bgColor));

        QVBoxLayout layout(&dialog);


        QLabel titleLabel("Система управління фітнес-клубом", &dialog);
        titleLabel.setStyleSheet(QString("font-size: 18px; font-weight: bold; color: %1; margin-bottom: 5px;").arg(textColor));
        titleLabel.setAlignment(Qt::AlignCenter);
        layout.addWidget(&titleLabel);


        QLabel descLabel("Програмний комплекс для автоматизації записів клієнтів, управління розкладом та базою тренерів.", &dialog);
        descLabel.setWordWrap(true);
        descLabel.setStyleSheet(QString("font-size: 14px; color: %1; margin-bottom: 10px;").arg(subTextColor));
        descLabel.setAlignment(Qt::AlignCenter);
        layout.addWidget(&descLabel);


        QListWidget listWidget(&dialog);
        listWidget.setStyleSheet(QString(R"(
            QListWidget { border: 1px solid %2; border-radius: 8px; padding: 5px; font-size: 14px; background-color: %3; color: %4; }
            QListWidget::item { padding: 10px; border-bottom: 1px solid %2; }
            QListWidget::item:selected { background-color: %2; color: %1; font-weight: bold; border-radius: 4px; }
        )").arg(accentColor, borderColor, panelColor, textColor));


        listWidget.addItem("📌 Версія: 1.0");
        listWidget.addItem("👩‍💻 Розробник: Верстяк Анастасія Андріївна");
        listWidget.addItem("⚙️ Технології: C++, Qt, SQLite");
        listWidget.addItem("📍 Локація: Чернівці, 2026 рік");

        layout.addWidget(&listWidget);


        QPushButton closeBtn("ОК", &dialog);
        closeBtn.setStyleSheet(QString(R"(
            QPushButton { background-color: %1; color: white; border: 1px solid transparent; border-radius: 8px; padding: 10px; font-weight: bold; font-size: 14px; }
            QPushButton:hover { opacity: 0.8; border: 1px solid %1; }
        )").arg(accentColor));
        layout.addWidget(&closeBtn);

        connect(&closeBtn, &QPushButton::clicked, &dialog, &QDialog::accept);

        dialog.exec();
    });

    connect(ui->action_3, &QAction::triggered, this, [=]() {
        SettingsDialog settingsDlg(this);
        settingsDlg.exec();
        loadCards();
        applyTheme();
    });

    connect(ui->action_4, &QAction::triggered, this, [=]() {
        ReportsDialog reportsDlg(this);
        reportsDlg.exec();
    });

    connect(ui->action_Exit, &QAction::triggered, this, [=]() {


        if (!sessionBookings.isEmpty()) {


            QString finalMessage = QString("Дякуємо за запис, %1!\n\nВи записалися на такі заняття:\n%2\n\nЧекаємо на Вас у нашому фітнес-клубі!")
                                       .arg(lastClientName, sessionBookings.join("\n"));

            QMessageBox::information(this, "До зустрічі!", finalMessage);


            sessionBookings.clear();
            lastClientName.clear();

        } else {
            QMessageBox::information(this, "До зустрічі!", "Дякуємо, що завітали! Чекаємо на вас знову.");
        }


        QApplication::quit();
    });

    applyTheme();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::loadCards() {
    QLayoutItem *child;
    while ((child = gridLayout->takeAt(0)) != nullptr) {
        if (child->widget()) {
            delete child->widget();
        }
        delete child;
    }


    QSettings settings("MyClubApp", "FitnessCRM");
    QString currentTheme = settings.value("Theme", "Світла тема").toString();
    QString accentColor = settings.value("AccentColor", "#7D6B9A").toString();

    QString cardBg       = (currentTheme == "Темна тема") ? "#27273A" : "white";
    QString textColor    = (currentTheme == "Темна тема") ? "#EAE8F0" : "#4A4453";
    QString subTextColor = (currentTheme == "Темна тема") ? "#A6A6C3" : "#666666";
    QString comboBg      = (currentTheme == "Темна тема") ? "#1E1E2E" : "white";
    QString borderColor  = (currentTheme == "Темна тема") ? "#3A3A50" : "#E5E3EB";

    int row = 0;
    int col = 0;

    QSqlQuery query;
    query.exec("SELECT Name, MIN(Price) as Price FROM Services GROUP BY Name LIMIT 4");

    while (query.next()) {
        QString serviceName = query.value("Name").toString();
        double price = query.value("Price").toDouble();

        QFrame* card = new QFrame();
        card->setStyleSheet(QString("QFrame { background-color: %1; border-radius: 12px; }").arg(cardBg));
        card->setFixedSize(320, 400);

        QVBoxLayout* cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(10, 10, 10, 15);

        QString imagePath = ":/fitness.jpg";
        if (serviceName.contains("Йога", Qt::CaseInsensitive)) imagePath = ":/yoga.jpg";
        else if (serviceName.contains("Пілатес", Qt::CaseInsensitive)) imagePath = ":/pilates.jpg";
        else if (serviceName.contains("Стретчинг", Qt::CaseInsensitive)) imagePath = ":/stretching.jpg";

        QLabel* imageLabel = new QLabel();
        QPixmap pix(imagePath);
        imageLabel->setPixmap(pix.scaled(300, 180, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
        imageLabel->setFixedSize(300, 180);
        cardLayout->addWidget(imageLabel);

        QLabel* titleLabel = new QLabel(serviceName);
        titleLabel->setStyleSheet(QString("font-weight: bold; font-size: 18px; color: %1; margin-top: 10px; border: none;").arg(textColor));
        cardLayout->addWidget(titleLabel);

        QLabel* priceLabel = new QLabel(QString("Вартість: %1 грн").arg(price));
        priceLabel->setStyleSheet(QString("font-size: 14px; color: %1; border: none;").arg(subTextColor));
        cardLayout->addWidget(priceLabel);


        QComboBox* trainerCombo = new QComboBox();
        trainerCombo->setStyleSheet(QString(
                                        "QComboBox {"
                                        "   background: %1;"
                                        "   color: %2;"
                                        "   border: 1px solid %3;"
                                        "   border-radius: 6px;"
                                        "   padding: 5px;"
                                        "}"
                                        "QComboBox::drop-down {"
                                        "   border: none;"
                                        "   width: 30px;"
                                        "}"
                                        "QComboBox QAbstractItemView {"
                                        "   background: %1;"
                                        "   color: %2;"
                                        "   selection-background-color: %4;"
                                        "   border: 1px solid %3;"
                                        "   outline: none;"
                                        "}"
                                        ).arg(comboBg, textColor, borderColor, accentColor));

        QSqlQuery trainerQuery;
        trainerQuery.prepare("SELECT DISTINCT t.FullName FROM Services s "
                             "JOIN Trainers t ON s.ID_trainer = t.ID_trainer "
                             "WHERE s.Name = ?");
        trainerQuery.addBindValue(serviceName);
        trainerQuery.exec();

        while (trainerQuery.next()) {
            trainerCombo->addItem(trainerQuery.value("FullName").toString());
        }

        if (trainerCombo->count() == 0) {
            trainerCombo->addItem("Тренерів поки немає");
            trainerCombo->setEnabled(false);
        }
        cardLayout->addWidget(trainerCombo);

        QPushButton* bookButton = new QPushButton("ЗАПИСАТИСЬ");
        bookButton->setCursor(Qt::PointingHandCursor);

        bookButton->setStyleSheet(QString(
                                      "QPushButton {"
                                      "   background-color: %1;"
                                      "   color: white;"
                                      "   border-radius: 6px;"
                                      "   padding: 10px;"
                                      "   font-weight: bold;"
                                      "   margin-top: 10px;"
                                      "   border: 1px solid transparent;"
                                      "}"
                                      "QPushButton:hover {"
                                      "   background-color: transparent;"
                                      "   color: %1;"
                                      "   border: 1px solid %1;"
                                      "}"
                                      ).arg(accentColor));

        if (trainerCombo->count() == 0 || trainerCombo->currentText() == "Тренерів поки немає") {
            bookButton->setEnabled(false);
            bookButton->setStyleSheet(QString("QPushButton { background-color: %1; color: %2; border-radius: 6px; padding: 10px; font-weight: bold; margin-top: 10px; }").arg(borderColor, subTextColor));
        }
        cardLayout->addWidget(bookButton);

        connect(bookButton, &QPushButton::clicked, this, [=]() {
            QStringList times;
            if (serviceName == "Йога") times << "08:00" << "18:30" << "20:00";
            else if (serviceName == "Пілатес") times << "10:00" << "14:00" << "18:00";
            else times << "09:00" << "17:00" << "19:00";

            BookingDialog dlg(serviceName, times, this);
            if (dlg.exec() == QDialog::Accepted) {
                QSqlQuery queryClient;
                queryClient.prepare("INSERT INTO Clients (FullName, Phone) VALUES (?, ?)");
                queryClient.addBindValue(dlg.getClientName());
                queryClient.addBindValue(dlg.getClientPhone());

                if (!queryClient.exec()) {
                    QMessageBox::critical(this, "Помилка", queryClient.lastError().text());
                    return;
                }
                int clientId = queryClient.lastInsertId().toInt();

                QSqlQuery queryService;
                queryService.prepare("SELECT ID_service FROM Services WHERE Name = ? LIMIT 1");
                queryService.addBindValue(serviceName);
                if (!queryService.exec() || !queryService.next()) return;
                int serviceId = queryService.value(0).toInt();

                QSqlQuery queryBooking;
                queryBooking.prepare("INSERT INTO Bookings (ID_client, ID_service, BookingDate, BookingTime) VALUES (?, ?, ?, ?)");
                queryBooking.addBindValue(clientId);
                queryBooking.addBindValue(serviceId);
                queryBooking.addBindValue(dlg.getSelectedDate());
                queryBooking.addBindValue(dlg.getSelectedTime());

                if (queryBooking.exec()) {
                    QMessageBox::information(this, "Успіх", "Вас успішно записано на заняття!");


                    QString record = QString("📌 %1 (%2 о %3)").arg(serviceName, dlg.getSelectedDate(), dlg.getSelectedTime());
                    sessionBookings.append(record);


                    lastClientName = dlg.getClientName();
                }
            }
        });

        gridLayout->addWidget(card, row, col);
        col++;
        if (col > 1) {
            col = 0;
            row++;
        }
    }
}


void MainWindow::applyTheme() {
    QSettings settings("MyClubApp", "FitnessCRM");
    QString currentTheme = settings.value("Theme", "Світла тема").toString();
    QString accentColor = settings.value("AccentColor", "#7D6B9A").toString();


    QString bgColor     = (currentTheme == "Темна тема") ? "#1E1E2E" : "white";
    QString panelColor  = (currentTheme == "Темна тема") ? "#27273A" : "white";
    QString textColor   = (currentTheme == "Темна тема") ? "#EAE8F0" : "#4A4453";
    QString borderColor = (currentTheme == "Темна тема") ? "#3A3A50" : "#E5E3EB";

    this->setStyleSheet(QString(R"(
        QMainWindow { background-color: %2; }
        QWidget#centralwidget { background-color: %2; }


        QScrollArea { background-color: %2; border: none; }
        QWidget#scrollAreaWidgetContents { background-color: %2; }


        QLabel { color: %3; }


        QMenuBar { background-color: %2; color: %3; border-bottom: 1px solid %5; }
        QMenuBar::item:selected { background-color: %4; border-radius: 4px; }
        QMenu { background-color: %4; color: %3; border: 1px solid %5; }
        QMenu::item:selected { background-color: %1; color: white; }


        QMessageBox { background-color: %2; }
        QMessageBox QLabel { color: %3; font-size: 14px; }
        QMessageBox QPushButton {
            background-color: %1;
            color: white;
            border-radius: 6px;
            padding: 6px 20px;
            font-weight: bold;
            border: none;
            min-width: 60px;
        }
        QMessageBox QPushButton:hover {
            background-color: %4;
            color: %1;
            border: 1px solid %1;
        }

        QToolBar { background: transparent; border: none; }

    )").arg(accentColor, bgColor, textColor, panelColor, borderColor));
}