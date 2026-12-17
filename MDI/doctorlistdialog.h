#ifndef DOCTORLISTDIALOG_H
#define DOCTORLISTDIALOG_H

#include <QDialog>
#include <QVector>
#include "doctor.h"

namespace Ui {
class DoctorListDialog;
}

class DoctorListDialog : public QDialog {
    Q_OBJECT

public:
    explicit DoctorListDialog(QWidget *parent = nullptr);
    ~DoctorListDialog();

    void updateList(const QVector<Doctor*>& doctors);

private:
    Ui::DoctorListDialog *ui;
};

#endif // DOCTORLISTDIALOG_H
