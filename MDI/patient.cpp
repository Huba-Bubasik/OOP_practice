#include "patient.h"
#include <iostream>

Patient::Patient()
    : Person(), medicalCardNumber(0), diagnosis("Не вказано") {}

Patient::Patient(int id, const std::string& surname, const std::string& name,
                 const std::string& patronymic, const std::string& address,
                 const std::string& phone, int medicalCardNumber,
                 const std::string& diagnosis)
    : Person(id, surname, name, patronymic, address, phone),
      medicalCardNumber(medicalCardNumber), diagnosis(diagnosis) {}

Patient::Patient(const Patient& other)
    : Person(other), medicalCardNumber(other.medicalCardNumber),
      diagnosis(other.diagnosis) {}

Patient::~Patient() {}

int Patient::getMedicalCardNumber() const { return medicalCardNumber; }
std::string Patient::getDiagnosis() const { return diagnosis; }

void Patient::setMedicalCardNumber(int medicalCardNumber) {
    this->medicalCardNumber = medicalCardNumber;
}

void Patient::setDiagnosis(const std::string& diagnosis) {
    this->diagnosis = diagnosis;
}

void Patient::inputFromConsole() {
    Person::inputFromConsole();
    std::cout << "Введіть номер медичної карти: ";
    std::cin >> medicalCardNumber;
    std::cout << "Введіть діагноз (без пробілів): ";
    std::cin >> diagnosis;
}

void Patient::displayInfo() const {
    std::cout << "[Пацієнт]\n";
    Person::displayInfo();
    std::cout << "Номер медичної карти: " << medicalCardNumber << "\n"
              << "Діагноз: " << diagnosis << "\n"
              << "------------------------------------\n";
}

void Patient::showAction() const {
    std::cout << "Пацієнт " << surname << " " << name
              << " (медкарта №" << medicalCardNumber
              << ") проходить лікування за діагнозом: " << diagnosis << ".\n";
}

std::string Patient::toString() const {
    return "ID: " + std::to_string(id) +
           " | ПІБ: " + surname + " " + name + " " + patronymic +
           " | Адреса: " + address +
           " | Тел.: " + phone +
           " | Медкарта №: " + std::to_string(medicalCardNumber) +
           " | Діагноз: " + diagnosis;
}
