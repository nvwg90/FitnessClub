#ifndef MYBOOKINGSDIALOG_H
#define MYBOOKINGSDIALOG_H

#include <QDialog>
#include <QSqlQueryModel>

namespace Ui { class MyBookingsDialog; }

class MyBookingsDialog : public QDialog {
    Q_OBJECT

public:
    explicit MyBookingsDialog(QWidget *parent = nullptr);
    ~MyBookingsDialog();

private slots:
    void on_btnDelete_clicked();
    void on_btnEdit_clicked();
    void on_btnAddTrainer_clicked();
    void on_btnExport_clicked();
    void on_btnImport_clicked();
    void on_searchEdit_textChanged(const QString &text);


private:
    Ui::MyBookingsDialog *ui;
    QSqlQueryModel *model;

    void refreshTable(const QString &searchText = "");
};

#endif // MYBOOKINGSDIALOG_H