#ifndef DOCTORLISTDIALOG_H
#define DOCTORLISTDIALOG_H

#include <QDialog>
#include <QSqlDatabase>
#include <QSqlTableModel>

namespace Ui {
class DoctorListDialog;
}

class DoctorListDialog : public QDialog {
    Q_OBJECT

public:
    explicit DoctorListDialog(const QSqlDatabase& db, QWidget *parent = nullptr);
    ~DoctorListDialog();

    void refresh();

private:
    void setupModel(const QSqlDatabase& db);

    Ui::DoctorListDialog *ui;
    QSqlTableModel *model;
};

#endif // DOCTORLISTDIALOG_H
