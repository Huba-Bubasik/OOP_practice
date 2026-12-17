#include "patientlistdialog.h"
#include "ui_patientlistdialog.h"
#include "sqlitedbmanager.h"

#include <QAbstractItemView>
#include <QHeaderView>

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

    if (db.isOpen()) {
        model->select();
    }

    ui->tableView->setModel(model);
    ui->tableView->hideColumn(0);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setEditTriggers(QAbstractItemView::DoubleClicked |
                                   QAbstractItemView::EditKeyPressed);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
}

void PatientListDialog::refresh() {
    if (model != nullptr) {
        model->select();
    }
}
