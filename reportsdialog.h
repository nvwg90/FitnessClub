#ifndef REPORTSDIALOG_H
#define REPORTSDIALOG_H

#include <QDialog>
#include <QSqlQueryModel>
#include <QTimer>

namespace Ui { class ReportsDialog; }

class ReportsDialog : public QDialog {
    Q_OBJECT

public:
    explicit ReportsDialog(QWidget *parent = nullptr);
    ~ReportsDialog();

private slots:
    void on_btnGenerate_clicked();
    void updateProgress();

private:
    Ui::ReportsDialog *ui;
    QSqlQueryModel *model;
    QTimer *timer;
    int progressValue;
    QString accentColor;

    void loadReportData();
};

#endif // REPORTSDIALOG_H