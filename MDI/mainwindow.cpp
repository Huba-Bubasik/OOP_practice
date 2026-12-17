#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "patientdialog.h"
#include "doctordialog.h"
#include "appexceptions.h"

#include <QApplication>
#include <QDebug>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <memory>
#include <stdexcept>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow),
      dbManager(new SqliteDBManager()),
      patientListDialog(nullptr),
      doctorListDialog(nullptr) {
    ui->setupUi(this);
    setWindowTitle("MDI-додаток: Медичний облік (SQLite + Logging)");

    try {
        dbManager->connectToDataBase();
        if (!dbManager->getDB().isOpen()) {
            throw DatabaseException(
                "Не вдалося підключитися до локальної БД SQLite:\n" +
                dbManager->getDB().lastError().text()
            );
        }
        qInfo() << "MainWindow initialized with open SQLite database.";
    } catch (const DatabaseException& e) {
        const QString err = QString::fromUtf8(e.what());
        qCritical() << "DatabaseException in MainWindow constructor:" << err;
        QMessageBox::critical(this, "Помилка бази даних", err);
    } catch (const std::exception& e) {
        const QString err = QString::fromUtf8(e.what());
        qCritical() << "std::exception in MainWindow constructor:" << err;
        QMessageBox::critical(this, "Помилка ініціалізації", err);
    } catch (...) {
        qCritical() << "Unknown exception in MainWindow constructor.";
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
    qInfo() << "MainWindow closing.";
    dbManager->closeDataBase();
    delete dbManager;
    delete ui;
}

void MainWindow::openCreatePatientDialog() {
    qDebug() << "Opening PatientDialog.";
    PatientDialog dialog(this);
    connect(&dialog, &PatientDialog::patientCreated,
            this, &MainWindow::addPatient);
    dialog.exec();
}

void MainWindow::openCreateDoctorDialog() {
    qDebug() << "Opening DoctorDialog.";
    DoctorDialog dialog(this);
    connect(&dialog, &DoctorDialog::doctorCreated,
            this, &MainWindow::addDoctor);
    dialog.exec();
}

void MainWindow::togglePatientList() {
    if (patientListDialog->isVisible()) {
        qDebug() << "Hiding PatientListDialog.";
        patientListDialog->hide();
    } else {
        qDebug() << "Showing PatientListDialog.";
        patientListDialog->refresh();
        patientListDialog->show();
        patientListDialog->raise();
        patientListDialog->activateWindow();
    }
}

void MainWindow::toggleDoctorList() {
    if (doctorListDialog->isVisible()) {
        qDebug() << "Hiding DoctorListDialog.";
        doctorListDialog->hide();
    } else {
        qDebug() << "Showing DoctorListDialog.";
        doctorListDialog->refresh();
        doctorListDialog->show();
        doctorListDialog->raise();
        doctorListDialog->activateWindow();
    }
}

void MainWindow::addPatient(Patient *patient) {
    std::unique_ptr<Patient> guard(patient);
    try {
        if (!guard) {
            throw std::invalid_argument("Отримано нульовий вказівник Patient*.");
        }
        if (!dbManager->inserIntoTable(*guard)) {
            throw DatabaseException("Не вдалося зберегти запис пацієнта в таблицю Patients.");
        }
        patientListDialog->refresh();
        updateStatusLabel();
    } catch (const std::invalid_argument& e) {
        qWarning() << "Invalid argument in addPatient():" << QString::fromUtf8(e.what());
    } catch (const DatabaseException& e) {
        const QString err = QString::fromUtf8(e.what());
        qCritical() << "DatabaseException in addPatient():" << err;
        QMessageBox::warning(this, "Помилка бази даних", err);
    } catch (const std::exception& e) {
        qCritical() << "std::exception in addPatient():" << QString::fromUtf8(e.what());
    } catch (...) {
        qCritical() << "Unknown exception in addPatient().";
    }
}

void MainWindow::addDoctor(Doctor *doctor) {
    std::unique_ptr<Doctor> guard(doctor);
    try {
        if (!guard) {
            throw std::invalid_argument("Отримано нульовий вказівник Doctor*.");
        }
        if (!dbManager->inserIntoTable(*guard)) {
            throw DatabaseException("Не вдалося зберегти запис лікаря в таблицю Doctors.");
        }
        doctorListDialog->refresh();
        updateStatusLabel();
    } catch (const std::invalid_argument& e) {
        qWarning() << "Invalid argument in addDoctor():" << QString::fromUtf8(e.what());
    } catch (const DatabaseException& e) {
        const QString err = QString::fromUtf8(e.what());
        qCritical() << "DatabaseException in addDoctor():" << err;
        QMessageBox::warning(this, "Помилка бази даних", err);
    } catch (const std::exception& e) {
        qCritical() << "std::exception in addDoctor():" << QString::fromUtf8(e.what());
    } catch (...) {
        qCritical() << "Unknown exception in addDoctor().";
    }
}

int MainWindow::countRows(const QString& tableName) const {
    try {
        if (tableName != TABLE_PATIENTS && tableName != TABLE_DOCTORS) {
            throw std::invalid_argument(
                ("Недопустима назва таблиці: " + tableName).toUtf8().constData()
            );
        }

        QSqlDatabase db = dbManager->getDB();
        if (!db.isOpen()) {
            throw DatabaseException("Неможливо підрахувати записи: база даних не відкрита.");
        }

        QSqlQuery query(db);
        if (!query.exec("SELECT COUNT(*) FROM " + tableName)) {
            throw DatabaseException("Помилка SQL-запиту COUNT(*) для " + tableName + ": " +
                                    query.lastError().text());
        }
        if (query.next()) {
            return query.value(0).toInt();
        }
        return 0;
    } catch (const std::invalid_argument& e) {
        qWarning() << "std::invalid_argument in countRows():" << QString::fromUtf8(e.what());
        return 0;
    } catch (const DatabaseException& e) {
        qCritical() << "DatabaseException in countRows():" << QString::fromUtf8(e.what());
        return 0;
    } catch (const std::exception& e) {
        qDebug() << "std::exception in countRows():" << QString::fromUtf8(e.what());
        return 0;
    } catch (...) {
        qCritical() << "Unknown exception in countRows().";
        return 0;
    }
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
