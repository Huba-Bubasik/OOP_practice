#include "doctor.h"
#include <iostream>

Doctor::Doctor()
    : Person(), specialization("Не вказано"), experience(0) {}

Doctor::Doctor(int id, const std::string& surname, const std::string& name,
               const std::string& patronymic, const std::string& address,
               const std::string& phone, const std::string& specialization,
               int experience)
    : Person(id, surname, name, patronymic, address, phone),
      specialization(specialization), experience(experience) {}

Doctor::Doctor(const Doctor& other)
    : Person(other), specialization(other.specialization),
      experience(other.experience) {}

Doctor::~Doctor() {}

std::string Doctor::getSpecialization() const { return specialization; }
int Doctor::getExperience() const { return experience; }

void Doctor::setSpecialization(const std::string& specialization) {
    this->specialization = specialization;
}

void Doctor::setExperience(int experience) {
    this->experience = experience;
}

void Doctor::inputFromConsole() {
    Person::inputFromConsole();
    std::cout << "Введіть спеціалізацію: ";
    std::cin >> specialization;
    std::cout << "Введіть стаж роботи (років): ";
    std::cin >> experience;
}

void Doctor::displayInfo() const {
    std::cout << "[Лікар]\n";
    Person::displayInfo();
    std::cout << "Спеціалізація: " << specialization << "\n"
              << "Стаж роботи (років): " << experience << "\n"
              << "------------------------------------\n";
}

void Doctor::showAction() const {
    std::cout << "Лікар (" << specialization
              << ", стаж: " << experience
              << " р.) проводить огляд та лікування пацієнтів.\n";
}

std::string Doctor::toString() const {
    return "ID: " + std::to_string(id) +
           " | ПІБ: " + surname + " " + name + " " + patronymic +
           " | Адреса: " + address +
           " | Тел.: " + phone +
           " | Спеціалізація: " + specialization +
           " | Стаж: " + std::to_string(experience) + " р.";
}
