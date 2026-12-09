#include "patient.h"
#include <iostream>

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