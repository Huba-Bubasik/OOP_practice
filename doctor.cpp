#include "doctor.h"
#include <iostream>

Doctor::Doctor()
    : id(0), surname("Не вказано"), name("Не вказано"), patronymic("Не вказано"),
    address("Не вказано"), phone("Не вказано"),
    specialization("Не визначено"), workExperience(0) {}

Doctor::Doctor(int id, const std::string& surname, const std::string& name,
               const std::string& patronymic, const std::string& address,
               const std::string& phone, const std::string& specialization,
               int workExperience)
    : id(id), surname(surname), name(name), patronymic(patronymic),
    address(address), phone(phone),
    specialization(specialization), workExperience(workExperience) {}

Doctor::Doctor(const Doctor& other)
    : id(other.id), surname(other.surname), name(other.name),
    patronymic(other.patronymic), address(other.address), phone(other.phone),
    specialization(other.specialization), workExperience(other.workExperience) {}

Doctor::~Doctor() {}

int Doctor::getId() const { return id; }
std::string Doctor::getSurname() const { return surname; }
std::string Doctor::getName() const { return name; }
std::string Doctor::getPatronymic() const { return patronymic; }
std::string Doctor::getAddress() const { return address; }
std::string Doctor::getPhone() const { return phone; }
std::string Doctor::getSpecialization() const { return specialization; }
int Doctor::getWorkExperience() const { return workExperience; }

void Doctor::setId(int id) { this->id = id; }
void Doctor::setSurname(const std::string& surname) { this->surname = surname; }
void Doctor::setName(const std::string& name) { this->name = name; }
void Doctor::setPatronymic(const std::string& patronymic) { this->patronymic = patronymic; }
void Doctor::setAddress(const std::string& address) { this->address = address; }
void Doctor::setPhone(const std::string& phone) { this->phone = phone; }
void Doctor::setSpecialization(const std::string& specialization) { this->specialization = specialization; }
void Doctor::setWorkExperience(int workExperience) { this->workExperience = workExperience; }

void Doctor::displayInfo() const {
    std::cout << "ID лікаря: " << id << "\n"
              << "ПІБ: " << surname << " " << name << " " << patronymic << "\n"
              << "Адреса: " << address << "\n"
              << "Телефон: " << phone << "\n"
              << "Спеціалізація: " << specialization << "\n"
              << "Стаж роботи (років): " << workExperience << "\n"
              << "----------------------------------------\n";
}