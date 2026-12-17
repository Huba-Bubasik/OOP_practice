#include "patientlistdialog.h"
#include "ui_patientlistdialog.h"
#include "sqlitedbmanager.h"
#include "appexceptions.h"

#include <QAbstractItemView>
#include <QDebug>
#include <QHeaderView>
#include <QMessageBox>
#include <QSqlError>
#include <stdexcept>

PatientListDialog::PatientListDialog(const QSqlDatabase& db, QWidget *parent)
    : QDialog(parent), ui(new Ui::PatientListDialog), model(nullptr) {
    ui->setupUi(this);
    setModal(false);
    setWindowTitle("Список пацієнтів (Patient) — SQLite");

    setupModel(db);
}

PatientListDialog::~PatientListDialog() {
    delete ui;
}

void PatientListDialog::setupModel(const QSqlDatabase& db) {
    try {
        model = new QSqlTableModel(this, db);
        model->setTable(TABLE_PATIENTS);
        model->setEditStrategy(QSqlTableModel::OnFieldChange);

        model->setHeaderData(0, Qt::Horizontal, "№ запису");
        model->setHeaderData(1, Qt::Horizontal, "ID");
        model->setHeaderData(2, Qt::Horizontal, "Прізвище");
        model->setHeaderData(3, Qt::Horizontal, "Ім'я");
        model->setHeaderData(4, Qt::Horizontal, "По батькові");
        model->setHeaderData(5, Qt::Horizontal, "Адреса");
        model->setHeaderData(6, Qt::Horizontal, "Телефон");
        model->setHeaderData(7, Qt::Horizontal, "№ медкарти");
        model->setHeaderData(8, Qt::Horizontal, "Діагноз");

        if (!db.isOpen()) {
            throw DatabaseException("Не вдалося завантажити модель Patients: БД не відкрита.");
        }
        if (!model->select()) {
            throw DatabaseException("Помилка вибірки з таблиці Patients: " +
                                    model->lastError().text());
        }

        ui->tableView->setModel(model);
        ui->tableView->hideColumn(0);
        ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
        ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
        ui->tableView->setEditTriggers(QAbstractItemView::DoubleClicked |
                                       QAbstractItemView::EditKeyPressed);
        ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
        ui->tableView->horizontalHeader()->setStretchLastSection(true);

        qDebug() << "PatientListDialog model initialized. Rows:" << model->rowCount();
    } catch (const DatabaseException& e) {
        qCritical() << "DatabaseException in PatientListDialog::setupModel():"
                    << QString::fromUtf8(e.what());
    } catch (const std::exception& e) {
        qWarning() << "std::exception in PatientListDialog::setupModel():"
                   << QString::fromUtf8(e.what());
    } catch (...) {
        qCritical() << "Unknown exception in PatientListDialog::setupModel().";
    }
}

void PatientListDialog::refresh() {
    try {
        if (model == nullptr) {
            throw std::runtime_error("Модель PatientListDialog не ініціалізована.");
        }
        if (!model->select()) {
            throw DatabaseException("Не вдалося оновити таблицю Patients: " +
                                    model->lastError().text());
        }
        qDebug() << "PatientListDialog refreshed. Rows:" << model->rowCount();
    } catch (const DatabaseException& e) {
        const QString err = QString::fromUtf8(e.what());
        qCritical() << "DatabaseException in PatientListDialog::refresh():" << err;
        QMessageBox::warning(this, "Помилка оновлення", err);
    } catch (const std::exception& e) {
        qWarning() << "std::exception in PatientListDialog::refresh():"
                   << QString::fromUtf8(e.what());
    } catch (...) {
        qCritical() << "Unknown exception in PatientListDialog::refresh().";
    }
}
