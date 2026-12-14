#ifndef PERSON_H
#define PERSON_H

#include <string>

class Person {
protected:
    int id;
    std::string surname;
    std::string name;
    std::string patronymic;
    std::string address;
    std::string phone;

public:
    Person();
    Person(int id, const std::string& surname, const std::string& name,
           const std::string& patronymic, const std::string& address,
           const std::string& phone);
    Person(const Person& other);
    virtual ~Person();

    int getId() const;
    std::string getSurname() const;
    std::string getName() const;
    std::string getPatronymic() const;
    std::string getAddress() const;
    std::string getPhone() const;

    void setId(int id);
    void setSurname(const std::string& surname);
    void setName(const std::string& name);
    void setPatronymic(const std::string& patronymic);
    void setAddress(const std::string& address);
    void setPhone(const std::string& phone);

    virtual void inputFromConsole();
    virtual void displayInfo() const;

    // Суто віртуальний метод (робить клас абстрактним та поліморфним)
    virtual void showAction() const = 0;
};

#endif // PERSON_H