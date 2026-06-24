#ifndef EDITBOOKINGDIALOG_H
#define EDITBOOKINGDIALOG_H

#include <QDialog>
#include <QDate>

namespace Ui { class EditBookingDialog; }

class EditBookingDialog : public QDialog {
    Q_OBJECT

public:
    explicit EditBookingDialog(int bookingId, QString clientName, QString serviceName, QDate currentDate, QString currentTime, QWidget *parent = nullptr);
    ~EditBookingDialog();

private slots:
    void on_btnSave_clicked();
    void on_btnCancel_clicked();

private:
    Ui::EditBookingDialog *ui;
    int currentBookingId;
};

#endif // EDITBOOKINGDIALOG_H