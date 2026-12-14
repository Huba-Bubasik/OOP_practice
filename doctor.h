#pragma once
#include <string>
#include "person.h"

class Doctor : public Person {
private:
    std::string specialization;
    int workExperience;

public:
    Doctor();
    Doctor(int id,
           const std::string& surname,
           const std::string& name,
           const std::string& patronymic,
           const std::string& birthDate,
           const std::string& phone,
           const std::string& specialization,
           int workExperience);
    Doctor(const Doctor& other);
    ~Doctor();

    std::string getSpecialization() const;
    int getWorkExperience() const;

    void setSpecialization(const std::string& specialization);
    void setWorkExperience(int workExperience);

    void inputFromConsole() override;
    void displayInfo() const override;
    void showAction() const override;
};