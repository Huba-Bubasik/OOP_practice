#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), person(nullptr) {
    ui->setupUi(this);
    setWindowTitle("SDI-додаток: Облік осіб (Person)");
}

MainWindow::~MainWindow() {
    delete person;
    delete ui;
}

void MainWindow::on_createButton_clicked() {
    QString idText = ui->idEdit->text().trimmed();
    QString surname = ui->surnameEdit->text().trimmed();
    QString name = ui->nameEdit->text().trimmed();
    QString patronymic = ui->patronymicEdit->text().trimmed();
    QString address = ui->addressEdit->text().trimmed();
    QString phone = ui->phoneEdit->text().trimmed();

    if (idText.isEmpty() || surname.isEmpty() || name.isEmpty() ||
        patronymic.isEmpty() || address.isEmpty() || phone.isEmpty()) {
        QMessageBox::warning(this, "Помилка вводу",
                             "Потрібно заповнити усі обов'язкові поля!");
        return;
    }

    bool ok = false;
    int id = idText.toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "Помилка вводу",
                             "Поле ID має містити ціле число!");
        return;
    }

    if (!ui->confirmCheckBox->isChecked()) {
        QMessageBox::warning(this, "Підтвердження",
                             "Потрібно підтвердити коректність введених даних!");
        return;
    }

    delete person;
    person = new Person(id,
                        surname.toStdString(),
                        name.toStdString(),
                        patronymic.toStdString(),
                        address.toStdString(),
                        phone.toStdString());

    QMessageBox::information(this, "Об'єкт створено",
                             "Новий об'єкт класу Person успішно створено!\n\n" +
                                 QString::fromStdString(person->toString()));
}

void MainWindow::on_actionCreateObject_triggered() {
    on_createButton_clicked();
}

void MainWindow::on_actionShowObject_triggered() {
    if (person == nullptr) {
        QMessageBox::warning(this, "Інформація",
                             "Об'єкт ще не створено! Спочатку заповніть поля та натисніть «Створити об'єкт».");
        return;
    }

    QMessageBox::information(this, "Створений об'єкт",
                             QString::fromStdString(person->toString()));
}

void MainWindow::on_actionExit_triggered() {
    close();
}