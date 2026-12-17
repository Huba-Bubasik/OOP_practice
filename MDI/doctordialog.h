#ifndef DOCTORDIALOG_H
#define DOCTORDIALOG_H

#include <QDialog>
#include "doctor.h"

namespace Ui {
class DoctorDialog;
}

class DoctorDialog : public QDialog {
    Q_OBJECT

public:
    explicit DoctorDialog(QWidget *parent = nullptr);
    ~DoctorDialog();

signals:
    void doctorCreated(Doctor *doctor);

private slots:
    void onCreateClicked();

private:
    Ui::DoctorDialog *ui;
};

#endif // DOCTORDIALOG_H
