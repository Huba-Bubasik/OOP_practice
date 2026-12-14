#include "doctor.h"
#include <iostream>

Doctor::Doctor()
    : Person(), specialization("Не визначено"), workExperience(0) {}

Doctor::Doctor(int id, const std::string& surname, const std::string& name,
               const std::string& patronymic, const std::string& address,
               const std::string& phone, const std::string& specialization,
               int workExperience)
    : Person(id, surname, name, patronymic, address, phone),
    specialization(specialization), workExperience(workExperience) {}

Doctor::Doctor(const Doctor& other)
    : Person(other), specialization(other.specialization),
    workExperience(other.workExperience) {}

Doctor::~Doctor() {}

std::string Doctor::getSpecialization() const { return specialization; }
int Doctor::getWorkExperience() const { return workExperience; }

void Doctor::setSpecialization(const std::string& specialization) { this->specialization = specialization; }
void Doctor::setWorkExperience(int workExperience) { this->workExperience = workExperience; }

void Doctor::inputFromConsole() {
    Person::inputFromConsole();
    std::cout << "Введіть спеціалізацію (без пробілів): ";
    std::cin >> specialization;
    std::cout << "Введіть стаж роботи (років): ";
    std::cin >> workExperience;
}

void Doctor::displayInfo() const {
    std::cout << "[Лікар]\n";
    Person::displayInfo();
    std::cout << "Спеціалізація: " << specialization << "\n"
              << "Стаж роботи (років): " << workExperience << "\n"
              << "----------------------------------------\n";
}

void Doctor::showAction() const {
    std::cout << "Лікар " << surname << " " << name
              << " (спеціалізація: " << specialization
              << ", стаж: " << workExperience << " р.) проводить прийом пацієнтів.\n";
}