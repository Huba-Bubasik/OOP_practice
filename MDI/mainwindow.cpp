#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "patientdialog.h"
#include "doctordialog.h"
#include <QApplication>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow),
      patientListDialog(new PatientListDialog(this)),
      doctorListDialog(new DoctorListDialog(this)) {
    ui->setupUi(this);
    setWindowTitle("MDI-додаток: Медичний облік");

    connect(ui->createPatientButton, &QPushButton::clicked,
            this, &MainWindow::openCreatePatientDialog);
    connect(ui->createDoctorButton, &QPushButton::clicked,
            this, &MainWindow::openCreateDoctorDialog);
    connect(ui->togglePatientsButton, &QPushButton::clicked,
            this, &MainWindow::togglePatientList);
    connect(ui->toggleDoctorsButton, &QPushButton::clicked,
            this, &MainWindow::toggleDoctorList);
    connect(ui->exitButton, &QPushButton::clicked,
            qApp, &QApplication::quit);

    updateStatusLabel();
}

MainWindow::~MainWindow() {
    for (Patient *p : patients) {
        delete p;
    }
    for (Doctor *d : doctors) {
        delete d;
    }
    delete ui;
}

void MainWindow::openCreatePatientDialog() {
    PatientDialog dialog(this);
    connect(&dialog, &PatientDialog::patientCreated,
            this, &MainWindow::addPatient);
    dialog.exec();
}

void MainWindow::openCreateDoctorDialog() {
    DoctorDialog dialog(this);
    connect(&dialog, &DoctorDialog::doctorCreated,
            this, &MainWindow::addDoctor);
    dialog.exec();
}

void MainWindow::togglePatientList() {
    if (patientListDialog->isVisible()) {
        patientListDialog->hide();
    } else {
        patientListDialog->updateList(patients);
        patientListDialog->show();
        patientListDialog->raise();
        patientListDialog->activateWindow();
    }
}

void MainWindow::toggleDoctorList() {
    if (doctorListDialog->isVisible()) {
        doctorListDialog->hide();
    } else {
        doctorListDialog->updateList(doctors);
        doctorListDialog->show();
        doctorListDialog->raise();
        doctorListDialog->activateWindow();
    }
}

void MainWindow::addPatient(Patient *patient) {
    patients.append(patient);
    patientListDialog->updateList(patients);
    updateStatusLabel();
}

void MainWindow::addDoctor(Doctor *doctor) {
    doctors.append(doctor);
    doctorListDialog->updateList(doctors);
    updateStatusLabel();
}

void MainWindow::updateStatusLabel() {
    ui->statusLabel->setText(
        QString("Збережено об'єктів — Пацієнтів: %1 | Лікарів: %2")
            .arg(patients.size())
            .arg(doctors.size())
    );
}
