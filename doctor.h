#ifndef DOCTOR_H
#define DOCTOR_H

#include "person.h"
#include <string>

class Doctor : public Person {
private:
    std::string specialization;
    int workExperience;

public:
    Doctor();
    Doctor(int id, const std::string& surname, const std::string& name,
           const std::string& patronymic, const std::string& address,
           const std::string& phone, const std::string& specialization,
           int workExperience);
    Doctor(const Doctor& other);
    ~Doctor() override;

    std::string getSpecialization() const;
    int getWorkExperience() const;

    void setSpecialization(const std::string& specialization);
    void setWorkExperience(int workExperience);

    void displayInfo() const override;
};

#endif // DOCTOR_H