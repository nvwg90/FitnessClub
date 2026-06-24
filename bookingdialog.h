#ifndef BOOKINGDIALOG_H
#define BOOKINGDIALOG_H

#include <QDialog>
#include <QStringList>
#include <QRadioButton>
#include <vector>

namespace Ui { class BookingDialog; }

class BookingDialog : public QDialog {
    Q_OBJECT

public:
    explicit BookingDialog(QString serviceName, QStringList times, QWidget *parent = nullptr);
    ~BookingDialog();

    QString getClientName() const;
    QString getClientPhone() const;
    QString getSelectedTime() const;
    QString getSelectedDate() const;
    bool needsEquipment() const;

private slots:
    void on_confirmButton_clicked();

private:
    Ui::BookingDialog *ui;
    std::vector<QRadioButton*> timeButtons;
};

#endif // BOOKINGDIALOG_H