#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "patient.h"
#include "doctor.h"
#include "sqlitedbmanager.h"
#include "patientlistdialog.h"
#include "doctorlistdialog.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void openCreatePatientDialog();
    void openCreateDoctorDialog();
    void togglePatientList();
    void toggleDoctorList();
    void addPatient(Patient *patient);
    void addDoctor(Doctor *doctor);

private:
    void updateStatusLabel();
    int countRows(const QString& tableName) const;

    Ui::MainWindow *ui;
    SqliteDBManager *dbManager;
    PatientListDialog *patientListDialog;
    DoctorListDialog *doctorListDialog;
};

#endif // MAINWINDOW_H
