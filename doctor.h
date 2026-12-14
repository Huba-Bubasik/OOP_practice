#ifndef DOCTOR_H
#define DOCTOR_H

#include <string>

class Doctor {
private:
    int id;
    std::string surname;
    std::string name;
    std::string patronymic;
    std::string address;
    std::string phone;
    std::string specialization;
    int workExperience;

public:
    Doctor();
    Doctor(int id, const std::string& surname, const std::string& name,
           const std::string& patronymic, const std::string& address,
           const std::string& phone, const std::string& specialization,
           int workExperience);
    Doctor(const Doctor& other);
    ~Doctor();

    int getId() const;
    std::string getSurname() const;
    std::string getName() const;
    std::string getPatronymic() const;
    std::string getAddress() const;
    std::string getPhone() const;
    std::string getSpecialization() const;
    int getWorkExperience() const;

    void setId(int id);
    void setSurname(const std::string& surname);
    void setName(const std::string& name);
    void setPatronymic(const std::string& patronymic);
    void setAddress(const std::string& address);
    void setPhone(const std::string& phone);
    void setSpecialization(const std::string& specialization);
    void setWorkExperience(int workExperience);

    void displayInfo() const;
};

#endif // DOCTOR_H