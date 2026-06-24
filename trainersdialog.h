#ifndef TRAINERSDIALOG_H
#define TRAINERSDIALOG_H

#include <QDialog>
#include <QSqlQueryModel>

namespace Ui { class TrainersDialog; }

class TrainersDialog : public QDialog {
    Q_OBJECT

public:
    explicit TrainersDialog(QWidget *parent = nullptr);
    ~TrainersDialog();

private slots:
    void on_btnAdd_clicked();
    void on_btnDelete_clicked();

private:
    Ui::TrainersDialog *ui;
    QSqlQueryModel *model;

    void refreshTable();
};

#endif // TRAINERSDIALOG_H