#include "patient.h"
#include <iostream>

Patient::Patient()
    : Person(), medicalCardNumber(0), diagnosis("Не визначено") {}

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

void Patient::setMedicalCardNumber(int medicalCardNumber) { this->medicalCardNumber = medicalCardNumber; }
void Patient::setDiagnosis(const std::string& diagnosis) { this->diagnosis = diagnosis; }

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
              << "----------------------------------------\n";
}

void Patient::showAction() const {
    std::cout << "Пацієнт " << surname << " " << name
              << " (медкарта №" << medicalCardNumber
              << ") проходить лікування за діагнозом: " << diagnosis << ".\n";
}

std::istream& operator>>(std::istream& in, Patient& p) {
    std::cout << "Введіть дані пацієнта (ID Прізвище Ім'я По_батькові Адреса Телефон Медкарта Діагноз):\n";
    in >> p.id >> p.surname >> p.name >> p.patronymic
        >> p.address >> p.phone >> p.medicalCardNumber >> p.diagnosis;
    return in;
}

std::ostream& operator<<(std::ostream& out, const Patient& p) {
    out << "ID: " << p.id
        << " | ПІБ: " << p.surname << " " << p.name << " " << p.patronymic
        << " | Адреса: " << p.address
        << " | Тел.: " << p.phone
        << " | Медкарта №" << p.medicalCardNumber
        << " | Діагноз: " << p.diagnosis;
    return out;
}

bool Patient::operator==(const Patient& other) const {
    return id == other.id &&
           surname == other.surname &&
           name == other.name &&
           patronymic == other.patronymic &&
           address == other.address &&
           phone == other.phone &&
           medicalCardNumber == other.medicalCardNumber &&
           diagnosis == other.diagnosis;
}