#include "doctorlistdialog.h"
#include "ui_doctorlistdialog.h"
#include "sqlitedbmanager.h"
#include "appexceptions.h"

#include <QAbstractItemView>
#include <QDebug>
#include <QHeaderView>
#include <QMessageBox>
#include <QSqlError>
#include <stdexcept>

DoctorListDialog::DoctorListDialog(const QSqlDatabase& db, QWidget *parent)
    : QDialog(parent), ui(new Ui::DoctorListDialog), model(nullptr) {
    ui->setupUi(this);
    setModal(false);
    setWindowTitle("Список лікарів (Doctor) — SQLite");

    setupModel(db);
}

DoctorListDialog::~DoctorListDialog() {
    delete ui;
}

void DoctorListDialog::setupModel(const QSqlDatabase& db) {
    try {
        model = new QSqlTableModel(this, db);
        model->setTable(TABLE_DOCTORS);
        model->setEditStrategy(QSqlTableModel::OnFieldChange);

        model->setHeaderData(0, Qt::Horizontal, "№ запису");
        model->setHeaderData(1, Qt::Horizontal, "ID");
        model->setHeaderData(2, Qt::Horizontal, "Прізвище");
        model->setHeaderData(3, Qt::Horizontal, "Ім'я");
        model->setHeaderData(4, Qt::Horizontal, "По батькові");
        model->setHeaderData(5, Qt::Horizontal, "Адреса");
        model->setHeaderData(6, Qt::Horizontal, "Телефон");
        model->setHeaderData(7, Qt::Horizontal, "Спеціалізація");
        model->setHeaderData(8, Qt::Horizontal, "Стаж (років)");

        if (!db.isOpen()) {
            throw DatabaseException("Не вдалося завантажити модель Doctors: БД не відкрита.");
        }
        if (!model->select()) {
            throw DatabaseException("Помилка вибірки з таблиці Doctors: " +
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

        qDebug() << "DoctorListDialog model initialized. Rows:" << model->rowCount();
    } catch (const DatabaseException& e) {
        qCritical() << "DatabaseException in DoctorListDialog::setupModel():"
                    << QString::fromUtf8(e.what());
    } catch (const std::exception& e) {
        qWarning() << "std::exception in DoctorListDialog::setupModel():"
                   << QString::fromUtf8(e.what());
    } catch (...) {
        qCritical() << "Unknown exception in DoctorListDialog::setupModel().";
    }
}

void DoctorListDialog::refresh() {
    try {
        if (model == nullptr) {
            throw std::runtime_error("Модель DoctorListDialog не ініціалізована.");
        }
        if (!model->select()) {
            throw DatabaseException("Не вдалося оновити таблицю Doctors: " +
                                    model->lastError().text());
        }
        qDebug() << "DoctorListDialog refreshed. Rows:" << model->rowCount();
    } catch (const DatabaseException& e) {
        const QString err = QString::fromUtf8(e.what());
        qCritical() << "DatabaseException in DoctorListDialog::refresh():" << err;
        QMessageBox::warning(this, "Помилка оновлення", err);
    } catch (const std::exception& e) {
        qWarning() << "std::exception in DoctorListDialog::refresh():"
                   << QString::fromUtf8(e.what());
    } catch (...) {
        qCritical() << "Unknown exception in DoctorListDialog::refresh().";
    }
}
