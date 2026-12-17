#include "person.h"
#include <iostream>

Person::Person()
    : id(0), surname("Не вказано"), name("Не вказано"), patronymic("Не вказано"),
      address("Не вказано"), phone("Не вказано") {}

Person::Person(int id, const std::string& surname, const std::string& name,
               const std::string& patronymic, const std::string& address,
               const std::string& phone)
    : id(id), surname(surname), name(name), patronymic(patronymic),
      address(address), phone(phone) {}

Person::Person(const Person& other)
    : id(other.id), surname(other.surname), name(other.name),
      patronymic(other.patronymic), address(other.address), phone(other.phone) {}

Person::~Person() {}

int Person::getId() const { return id; }
std::string Person::getSurname() const { return surname; }
std::string Person::getName() const { return name; }
std::string Person::getPatronymic() const { return patronymic; }
std::string Person::getAddress() const { return address; }
std::string Person::getPhone() const { return phone; }

void Person::setId(int id) { this->id = id; }
void Person::setSurname(const std::string& surname) { this->surname = surname; }
void Person::setName(const std::string& name) { this->name = name; }
void Person::setPatronymic(const std::string& patronymic) { this->patronymic = patronymic; }
void Person::setAddress(const std::string& address) { this->address = address; }
void Person::setPhone(const std::string& phone) { this->phone = phone; }

void Person::inputFromConsole() {
    std::cout << "Введіть ID: ";
    std::cin >> id;
    std::cout << "Введіть прізвище: ";
    std::cin >> surname;
    std::cout << "Введіть ім'я: ";
    std::cin >> name;
    std::cout << "Введіть по батькові: ";
    std::cin >> patronymic;
    std::cout << "Введіть адресу (без пробілів): ";
    std::cin >> address;
    std::cout << "Введіть телефон: ";
    std::cin >> phone;
}

void Person::displayInfo() const {
    std::cout << "ID: " << id << "\n"
              << "ПІБ: " << surname << " " << name << " " << patronymic << "\n"
              << "Адреса: " << address << "\n"
              << "Телефон: " << phone << "\n";
}
