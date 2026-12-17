#include "doctorlistdialog.h"
#include "ui_doctorlistdialog.h"
#include <QListWidgetItem>

DoctorListDialog::DoctorListDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::DoctorListDialog) {
    ui->setupUi(this);
    setModal(false);
    setWindowTitle("Список лікарів (Doctor)");
}

DoctorListDialog::~DoctorListDialog() {
    delete ui;
}

void DoctorListDialog::updateList(const QVector<Doctor*>& doctors) {
    ui->listWidget->clear();
    for (const Doctor *doctor : doctors) {
        QListWidgetItem *item = new QListWidgetItem();
        item->setText(QString::fromStdString(doctor->toString()));
        ui->listWidget->addItem(item);
    }
}
