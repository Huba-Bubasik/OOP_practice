#ifndef PATIENT_H
#define PATIENT_H

#include "person.h"
#include <iostream>
#include <string>

class Patient : public Person {
private:
    int medicalCardNumber;
    std::string diagnosis;

public:
    Patient();
    Patient(int id, const std::string& surname, const std::string& name,
            const std::string& patronymic, const std::string& address,
            const std::string& phone, int medicalCardNumber,
            const std::string& diagnosis);
    Patient(const Patient& other);
    ~Patient() override;

    int getMedicalCardNumber() const;
    std::string getDiagnosis() const;

    void setMedicalCardNumber(int medicalCardNumber);
    void setDiagnosis(const std::string& diagnosis);

    void inputFromConsole() override;
    void displayInfo() const override;
    void showAction() const override;

    friend std::istream& operator>>(std::istream& in, Patient& p);
    friend std::ostream& operator<<(std::ostream& out, const Patient& p);
    bool operator==(const Patient& other) const;
};

#endif // PATIENT_H