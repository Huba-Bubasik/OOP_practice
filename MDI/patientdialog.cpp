#include "patientdialog.h"
#include "ui_patientdialog.h"
#include <QMessageBox>
#include <QPushButton>

PatientDialog::PatientDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::PatientDialog) {
    ui->setupUi(this);
    setModal(true);
    setWindowTitle("Створити пацієнта (Patient)");

    connect(ui->createButton, &QPushButton::clicked,
            this, &PatientDialog::onCreateClicked);
}

PatientDialog::~PatientDialog() {
    delete ui;
}

void PatientDialog::onCreateClicked() {
    QString idText = ui->idEdit->text().trimmed();
    QString surname = ui->surnameEdit->text().trimmed();
    QString name = ui->nameEdit->text().trimmed();
    QString patronymic = ui->patronymicEdit->text().trimmed();
    QString address = ui->addressEdit->text().trimmed();
    QString phone = ui->phoneEdit->text().trimmed();
    QString cardText = ui->medicalCardEdit->text().trimmed();
    QString diagnosis = ui->diagnosisEdit->text().trimmed();

    if (idText.isEmpty() || surname.isEmpty() || name.isEmpty() ||
        patronymic.isEmpty() || address.isEmpty() || phone.isEmpty() ||
        cardText.isEmpty() || diagnosis.isEmpty()) {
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

    bool okCard = false;
    int medicalCard = cardText.toInt(&okCard);
    if (!okCard || medicalCard <= 0) {
        QMessageBox::warning(this, "Помилка вводу",
                             "Номер медичної карти має бути додатним цілим числом!");
        return;
    }

    Patient *patient = new Patient(id,
                                   surname.toStdString(),
                                   name.toStdString(),
                                   patronymic.toStdString(),
                                   address.toStdString(),
                                   phone.toStdString(),
                                   medicalCard,
                                   diagnosis.toStdString());

    emit patientCreated(patient);
    accept();
}
