#include "person.h"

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

std::string Person::toString() const {
    return "ID: " + std::to_string(id) + "\n" +
           "Прізвище: " + surname + "\n" +
           "Ім'я: " + name + "\n" +
           "По батькові: " + patronymic + "\n" +
           "Адреса: " + address + "\n" +
           "Телефон: " + phone;
}