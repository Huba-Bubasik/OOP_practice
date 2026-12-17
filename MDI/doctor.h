#ifndef DOCTOR_H
#define DOCTOR_H

#include "person.h"
#include <string>

class Doctor : public Person {
private:
    std::string specialization;
    int experience;

public:
    Doctor();
    Doctor(int id, const std::string& surname, const std::string& name,
           const std::string& patronymic, const std::string& address,
           const std::string& phone, const std::string& specialization,
           int experience);
    Doctor(const Doctor& other);
    ~Doctor() override;

    std::string getSpecialization() const;
    int getExperience() const;

    void setSpecialization(const std::string& specialization);
    void setExperience(int experience);

    void inputFromConsole() override;
    void displayInfo() const override;
    void showAction() const override;
    std::string toString() const;
};

#endif // DOCTOR_H
