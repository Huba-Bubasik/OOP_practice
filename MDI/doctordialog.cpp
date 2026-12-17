#include "doctordialog.h"
#include "ui_doctordialog.h"
#include <QMessageBox>
#include <QPushButton>

DoctorDialog::DoctorDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::DoctorDialog) {
    ui->setupUi(this);
    setModal(true);
    setWindowTitle("Створити лікаря (Doctor)");

    connect(ui->createButton, &QPushButton::clicked,
            this, &DoctorDialog::onCreateClicked);
}

DoctorDialog::~DoctorDialog() {
    delete ui;
}

void DoctorDialog::onCreateClicked() {
    QString idText = ui->idEdit->text().trimmed();
    QString surname = ui->surnameEdit->text().trimmed();
    QString name = ui->nameEdit->text().trimmed();
    QString patronymic = ui->patronymicEdit->text().trimmed();
    QString address = ui->addressEdit->text().trimmed();
    QString phone = ui->phoneEdit->text().trimmed();
    QString specialization = ui->specializationEdit->text().trimmed();
    QString expText = ui->experienceEdit->text().trimmed();

    if (idText.isEmpty() || surname.isEmpty() || name.isEmpty() ||
        patronymic.isEmpty() || address.isEmpty() || phone.isEmpty() ||
        specialization.isEmpty() || expText.isEmpty()) {
        QMessageBox::warning(this, "Помилка вводу",
                             "Потрібно заповнити усі обов'язкові поля!");
        return;
    }

    bool okId = false;
    int id = idText.toInt(&okId);
    if (!okId) {
        QMessageBox::warning(this, "Помилка вводу",
                             "Поле ID має містити ціле число!");
        return;
    }

    bool okExp = false;
    int experience = expText.toInt(&okExp);
    if (!okExp || experience < 0) {
        QMessageBox::warning(this, "Помилка вводу",
                             "Стаж роботи має бути невід'ємним цілим числом!");
        return;
    }

    Doctor *doctor = new Doctor(id,
                                surname.toStdString(),
                                name.toStdString(),
                                patronymic.toStdString(),
                                address.toStdString(),
                                phone.toStdString(),
                                specialization.toStdString(),
                                experience);

    emit doctorCreated(doctor);
    accept();
}
