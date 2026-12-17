#include "doctordialog.h"
#include "ui_doctordialog.h"
#include "appexceptions.h"

#include <QDebug>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <new>
#include <stdexcept>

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
    try {
        const QString idText = ui->idEdit->text().trimmed();
        const QString surname = ui->surnameEdit->text().trimmed();
        const QString name = ui->nameEdit->text().trimmed();
        const QString patronymic = ui->patronymicEdit->text().trimmed();
        const QString address = ui->addressEdit->text().trimmed();
        const QString phone = ui->phoneEdit->text().trimmed();
        const QString specialization = ui->specializationEdit->text().trimmed();
        const QString expText = ui->experienceEdit->text().trimmed();

        if (idText.isEmpty() || surname.isEmpty() || name.isEmpty() ||
            patronymic.isEmpty() || address.isEmpty() || phone.isEmpty() ||
            specialization.isEmpty() || expText.isEmpty()) {
            if (idText.isEmpty()) ui->idEdit->setFocus();
            else if (surname.isEmpty()) ui->surnameEdit->setFocus();
            else if (name.isEmpty()) ui->nameEdit->setFocus();
            else if (patronymic.isEmpty()) ui->patronymicEdit->setFocus();
            else if (address.isEmpty()) ui->addressEdit->setFocus();
            else if (phone.isEmpty()) ui->phoneEdit->setFocus();
            else if (specialization.isEmpty()) ui->specializationEdit->setFocus();
            else ui->experienceEdit->setFocus();

            throw ValidationException("Потрібно заповнити усі обов'язкові поля форми лікаря!");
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
            throw ValidationException("Некоректний формат номера телефону (приклад: +380968765432)!");
        }

        bool okExp = false;
        const int experience = expText.toInt(&okExp);
        if (!okExp) {
            ui->experienceEdit->setFocus();
            ui->experienceEdit->selectAll();
            throw ValidationException("Стаж роботи має бути цілим числом!");
        }
        if (experience < 0 || experience > 80) {
            ui->experienceEdit->setFocus();
            ui->experienceEdit->selectAll();
            throw std::out_of_range("Стаж роботи має знаходитись у діапазоні від 0 до 80 років!");
        }

        Doctor *doctor = new Doctor(id,
                                    surname.toStdString(),
                                    name.toStdString(),
                                    patronymic.toStdString(),
                                    address.toStdString(),
                                    phone.toStdString(),
                                    specialization.toStdString(),
                                    experience);

        qDebug() << "DoctorDialog validated successfully for ID:" << id;
        emit doctorCreated(doctor);
        accept();
    } catch (const ValidationException& e) {
        const QString err = QString::fromUtf8(e.what());
        qWarning() << "ValidationException in DoctorDialog:" << err;
        QMessageBox::warning(this, "Помилка вводу", err);
    } catch (const std::out_of_range& e) {
        const QString err = QString::fromUtf8(e.what());
        qWarning() << "std::out_of_range in DoctorDialog:" << err;
        QMessageBox::warning(this, "Некоректне значення", err);
    } catch (const std::bad_alloc& e) {
        qCritical() << "Memory allocation error in DoctorDialog:" << QString::fromUtf8(e.what());
        QMessageBox::critical(this, "Помилка пам'яті",
                              "Не вдалося виділити пам'ять для об'єкта Doctor.");
    } catch (const std::exception& e) {
        const QString err = QString::fromUtf8(e.what());
        qCritical() << "std::exception in DoctorDialog:" << err;
        QMessageBox::critical(this, "Помилка", err);
    } catch (...) {
        qCritical() << "Unknown exception in DoctorDialog::onCreateClicked().";
        QMessageBox::critical(this, "Невідома помилка",
                              "Виникла непередбачена помилка під час створення лікаря.");
    }
}
