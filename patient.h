#ifndef PATIENT_H
#define PATIENT_H

#include <iostream>
#include <string>

class Patient {
private:
    int id;
    std::string surname;
    std::string name;
    std::string patronymic;
    std::string address;
    std::string phone;
    int medicalCardNumber;
    std::string diagnosis;

public:
    Patient();
    Patient(int id, const std::string& surname, const std::string& name,
            const std::string& patronymic, const std::string& address,
            const std::string& phone, int medicalCardNumber,
            const std::string& diagnosis);
    Patient(const Patient& other);
    ~Patient();

    int getId() const;
    std::string getSurname() const;
    std::string getName() const;
    std::string getPatronymic() const;
    std::string getAddress() const;
    std::string getPhone() const;
    int getMedicalCardNumber() const;
    std::string getDiagnosis() const;

    void setId(int id);
    void setSurname(const std::string& surname);
    void setName(const std::string& name);
    void setPatronymic(const std::string& patronymic);
    void setAddress(const std::string& address);
    void setPhone(const std::string& phone);
    void setMedicalCardNumber(int medicalCardNumber);
    void setDiagnosis(const std::string& diagnosis);

    void displayInfo() const;

    // Перевантаження оператора зчитування з потоку
    friend std::istream& operator>>(std::istream& in, Patient& p);
    friend std::ostream& operator<<(std::ostream& out, const Patient& p);
    bool operator==(const Patient& other) const;
};

#endif // PATIENT_H