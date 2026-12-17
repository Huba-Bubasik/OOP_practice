#ifndef PATIENTLISTDIALOG_H
#define PATIENTLISTDIALOG_H

#include <QDialog>
#include <QVector>
#include "patient.h"

namespace Ui {
class PatientListDialog;
}

class PatientListDialog : public QDialog {
    Q_OBJECT

public:
    explicit PatientListDialog(QWidget *parent = nullptr);
    ~PatientListDialog();

    void updateList(const QVector<Patient*>& patients);

private:
    Ui::PatientListDialog *ui;
};

#endif // PATIENTLISTDIALOG_H
