#include "patientdialog.h"
#include "ui_patientdialog.h"
#include "appexceptions.h"

#include <QDebug>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <new>
#include <stdexcept>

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
    try {
        const QString idText = ui->idEdit->text().trimmed();
        const QString surname = ui->surnameEdit->text().trimmed();
        const QString name = ui->nameEdit->text().trimmed();
        const QString patronymic = ui->patronymicEdit->text().trimmed();
        const QString address = ui->addressEdit->text().trimmed();
        const QString phone = ui->phoneEdit->text().trimmed();
        const QString cardText = ui->medicalCardEdit->text().trimmed();
        const QString diagnosis = ui->diagnosisEdit->text().trimmed();

        if (idText.isEmpty() || surname.isEmpty() || name.isEmpty() ||
            patronymic.isEmpty() || address.isEmpty() || phone.isEmpty() ||
            cardText.isEmpty() || diagnosis.isEmpty()) {
            if (idText.isEmpty()) ui->idEdit->setFocus();
            else if (surname.isEmpty()) ui->surnameEdit->setFocus();
            else if (name.isEmpty()) ui->nameEdit->setFocus();
            else if (patronymic.isEmpty()) ui->patronymicEdit->setFocus();
            else if (address.isEmpty()) ui->addressEdit->setFocus();
            else if (phone.isEmpty()) ui->phoneEdit->setFocus();
            else if (cardText.isEmpty()) ui->medicalCardEdit->setFocus();
            else ui->diagnosisEdit->setFocus();

            throw ValidationException("Потрібно заповнити усі обов'язкові поля форми пацієнта!");
        }

        bool okId = false;
        const int id = idText.toInt(&okId);
        if (!okId || id <= 0) {
            ui->idEdit->setFocus();
            ui->idEdit->selectAll();
            throw ValidationException("Поле ID має містити додатне ціле число!");
        }

        if (surname.length() < 2 || name.length() < 2) {
            ui->surnameEdit->setFocus();
            throw ValidationException("Прізвище та ім'я мають містити щонайменше 2 символи!");
        }

        static const QRegularExpression phoneRegex("^\\+?[0-9\\s\\-\\(\\)]{7,20}$");
        if (!phoneRegex.match(phone).hasMatch()) {
            ui->phoneEdit->setFocus();
            ui->phoneEdit->selectAll();
            throw ValidationException("Некоректний формат номера телефону (приклад: +380961234567)!");
        }

        bool okCard = false;
        const int medicalCard = cardText.toInt(&okCard);
        if (!okCard) {
            ui->medicalCardEdit->setFocus();
            ui->medicalCardEdit->selectAll();
            throw ValidationException("Номер медичної карти має бути цілим числом!");
        }
        if (medicalCard <= 0) {
            ui->medicalCardEdit->setFocus();
            ui->medicalCardEdit->selectAll();
            throw std::out_of_range("Номер медичної карти має бути більшим за нуль!");
        }

        Patient *patient = new Patient(id,
                                       surname.toStdString(),
                                       name.toStdString(),
                                       patronymic.toStdString(),
                                       address.toStdString(),
                                       phone.toStdString(),
                                       medicalCard,
                                       diagnosis.toStdString());

        qDebug() << "PatientDialog validated successfully for ID:" << id;
        emit patientCreated(patient);
        accept();
    } catch (const ValidationException& e) {
        const QString err = QString::fromUtf8(e.what());
        qWarning() << "ValidationException in PatientDialog:" << err;
        QMessageBox::warning(this, "Помилка вводу", err);
    } catch (const std::out_of_range& e) {
        const QString err = QString::fromUtf8(e.what());
        qWarning() << "std::out_of_range in PatientDialog:" << err;
        QMessageBox::warning(this, "Некоректне значення", err);
    } catch (const std::bad_alloc& e) {
        qCritical() << "Memory allocation error in PatientDialog:" << QString::fromUtf8(e.what());
        QMessageBox::critical(this, "Помилка пам'яті",
                              "Не вдалося виділити пам'ять для об'єкта Patient.");
    } catch (const std::exception& e) {
        const QString err = QString::fromUtf8(e.what());
        qCritical() << "std::exception in PatientDialog:" << err;
        QMessageBox::critical(this, "Помилка", err);
    } catch (...) {
        qCritical() << "Unknown exception in PatientDialog::onCreateClicked().";
        QMessageBox::critical(this, "Невідома помилка",
                              "Виникла непередбачена помилка під час створення пацієнта.");
    }
}
