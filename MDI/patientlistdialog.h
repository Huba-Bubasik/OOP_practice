#ifndef PATIENTLISTDIALOG_H
#define PATIENTLISTDIALOG_H

#include <QDialog>
#include <QSqlDatabase>
#include <QSqlTableModel>

namespace Ui {
class PatientListDialog;
}

class PatientListDialog : public QDialog {
    Q_OBJECT

public:
    explicit PatientListDialog(const QSqlDatabase& db, QWidget *parent = nullptr);
    ~PatientListDialog();

    void refresh();

private:
    void setupModel(const QSqlDatabase& db);

    Ui::PatientListDialog *ui;
    QSqlTableModel *model;
};

#endif // PATIENTLISTDIALOG_H
