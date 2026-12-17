#include "patientlistdialog.h"
#include "ui_patientlistdialog.h"
#include <QListWidgetItem>

PatientListDialog::PatientListDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::PatientListDialog) {
    ui->setupUi(this);
    setModal(false);
    setWindowTitle("Список пацієнтів (Patient)");
}

PatientListDialog::~PatientListDialog() {
    delete ui;
}

void PatientListDialog::updateList(const QVector<Patient*>& patients) {
    ui->listWidget->clear();
    for (const Patient *patient : patients) {
        QListWidgetItem *item = new QListWidgetItem();
        item->setText(QString::fromStdString(patient->toString()));
        ui->listWidget->addItem(item);
    }
}
