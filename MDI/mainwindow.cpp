#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "patientdialog.h"
#include "doctordialog.h"

#include <QApplication>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlQuery>
#include <QVariant>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow),
      dbManager(new SqliteDBManager()),
      patientListDialog(nullptr),
      doctorListDialog(nullptr) {
    ui->setupUi(this);
    setWindowTitle("MDI-додаток: Медичний облік (SQLite)");

    dbManager->connectToDataBase();
    if (!dbManager->getDB().isOpen()) {
        QMessageBox::critical(this, "Помилка бази даних",
                              "Не вдалося підключитися до локальної БД SQLite:\n" +
                              dbManager->getDB().lastError().text());
    }

    patientListDialog = new PatientListDialog(dbManager->getDB(), this);
    doctorListDialog = new DoctorListDialog(dbManager->getDB(), this);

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
    dbManager->closeDataBase();
    delete dbManager;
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
        patientListDialog->refresh();
        patientListDialog->show();
        patientListDialog->raise();
        patientListDialog->activateWindow();
    }
}

void MainWindow::toggleDoctorList() {
    if (doctorListDialog->isVisible()) {
        doctorListDialog->hide();
    } else {
        doctorListDialog->refresh();
        doctorListDialog->show();
        doctorListDialog->raise();
        doctorListDialog->activateWindow();
    }
}

void MainWindow::addPatient(Patient *patient) {
    if (patient == nullptr) {
        return;
    }

    if (!dbManager->inserIntoTable(*patient)) {
        QMessageBox::warning(this, "Помилка бази даних",
                             "Не вдалося зберегти запис пацієнта в таблицю Patients.");
    }

    delete patient;
    patientListDialog->refresh();
    updateStatusLabel();
}

void MainWindow::addDoctor(Doctor *doctor) {
    if (doctor == nullptr) {
        return;
    }

    if (!dbManager->inserIntoTable(*doctor)) {
        QMessageBox::warning(this, "Помилка бази даних",
                             "Не вдалося зберегти запис лікаря в таблицю Doctors.");
    }

    delete doctor;
    doctorListDialog->refresh();
    updateStatusLabel();
}

int MainWindow::countRows(const QString& tableName) const {
    QSqlDatabase db = dbManager->getDB();
    if (!db.isOpen()) {
        return 0;
    }

    QSqlQuery query(db);
    if (query.exec("SELECT COUNT(*) FROM " + tableName) && query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

void MainWindow::updateStatusLabel() {
    const int patientCount = countRows(TABLE_PATIENTS);
    const int doctorCount = countRows(TABLE_DOCTORS);

    ui->statusLabel->setText(
        QString("У базі даних SQLite — Пацієнтів: %1 | Лікарів: %2")
            .arg(patientCount)
            .arg(doctorCount)
    );
}
