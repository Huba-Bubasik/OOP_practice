#include "patient.h"
#include <iostream>

Patient::Patient()
    : id(0), surname("Не вказано"), name("Не вказано"), patronymic("Не вказано"),
    address("Не вказано"), phone("Не вказано"), medicalCardNumber(0),
    diagnosis("Не визначено") {}

Patient::Patient(int id, const std::string& surname, const std::string& name,
                 const std::string& patronymic, const std::string& address,
                 const std::string& phone, int medicalCardNumber,
                 const std::string& diagnosis)
    : id(id), surname(surname), name(name), patronymic(patronymic),
    address(address), phone(phone), medicalCardNumber(medicalCardNumber),
    diagnosis(diagnosis) {}

Patient::Patient(const Patient& other)
    : id(other.id), surname(other.surname), name(other.name),
    patronymic(other.patronymic), address(other.address), phone(other.phone),
    medicalCardNumber(other.medicalCardNumber), diagnosis(other.diagnosis) {}

Patient::~Patient() {}

int Patient::getId() const { return id; }
std::string Patient::getSurname() const { return surname; }
std::string Patient::getName() const { return name; }
std::string Patient::getPatronymic() const { return patronymic; }
std::string Patient::getAddress() const { return address; }
std::string Patient::getPhone() const { return phone; }
int Patient::getMedicalCardNumber() const { return medicalCardNumber; }
std::string Patient::getDiagnosis() const { return diagnosis; }

void Patient::setId(int id) { this->id = id; }
void Patient::setSurname(const std::string& surname) { this->surname = surname; }
void Patient::setName(const std::string& name) { this->name = name; }
void Patient::setPatronymic(const std::string& patronymic) { this->patronymic = patronymic; }
void Patient::setAddress(const std::string& address) { this->address = address; }
void Patient::setPhone(const std::string& phone) { this->phone = phone; }
void Patient::setMedicalCardNumber(int medicalCardNumber) { this->medicalCardNumber = medicalCardNumber; }
void Patient::setDiagnosis(const std::string& diagnosis) { this->diagnosis = diagnosis; }

void Patient::displayInfo() const {
    std::cout << "ID пацієнта: " << id << "\n"
              << "ПІБ: " << surname << " " << name << " " << patronymic << "\n"
              << "Адреса: " << address << "\n"
              << "Телефон: " << phone << "\n"
              << "Номер медичної карти: " << medicalCardNumber << "\n"
              << "Діагноз: " << diagnosis << "\n"
              << "----------------------------------------\n";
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