#include "doctorlistdialog.h"
#include "ui_doctorlistdialog.h"
#include "sqlitedbmanager.h"

#include <QAbstractItemView>
#include <QHeaderView>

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

void DoctorListDialog::refresh() {
    if (model != nullptr) {
        model->select();
    }
}
