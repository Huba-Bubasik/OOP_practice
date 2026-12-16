#include <iostream>
#include <windows.h>
#include "vector.h"
#include "person.h"
#include "patient.h"
#include "doctor.h"

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    // 1. Перевірка Vector<int> (включно з розширенням capacity > 10 та pop_back)
    Vector<int> intVec;
    for (int i = 1; i <= 12; ++i) {
        intVec.push_back(i * 10);
    }
    intVec.pop_back(); // видаляємо останній елемент (120)

    std::cout << "=== Vector<int> (size=" << intVec.getSize()
              << ", capacity=" << intVec.getCapasity() << ") ===\n";
    std::cout << "Елементи: ";
    for (int i = 0; i < intVec.getSize(); ++i) {
        std::cout << intVec[i] << " ";
    }
    std::cout << "| at(2) = " << intVec.at(2) << "\n\n";

    // 2. Перевірка Vector<long>, Vector<float>, Vector<double>
    Vector<long> longVec;
    longVec.push_back(100000L);
    longVec.push_back(200000L);
    longVec.push_back(300000L);

    Vector<float> floatVec;
    floatVec.push_back(1.5f);
    floatVec.push_back(2.75f);
    floatVec.push_back(3.25f);

    Vector<double> doubleVec;
    doubleVec.push_back(10.125);
    doubleVec.push_back(20.625);

    std::cout << "=== Інші типи ===\n";
    std::cout << "Vector<long>:   " << longVec[0] << ", " << longVec[1] << ", " << longVec.at(2) << "\n";
    std::cout << "Vector<float>:  " << floatVec[0] << ", " << floatVec[1] << ", " << floatVec.at(2) << "\n";
    std::cout << "Vector<double>: " << doubleVec[0] << ", " << doubleVec.at(1) << "\n\n";

    // 3. Перевірка Vector<Person*> з 2 Patient та 2 Doctor
    Vector<Person*> people;
    // Якщо у твоєму Patient номер медкарти має тип std::string — візьми 1001 і 1002 у лапки
    people.push_back(new Patient(1, "Іваненко", "Іван", "Іванович", "Тернопіль", "+380971112233", 1001, "ГРВІ"));
    people.push_back(new Patient(2, "Петренко", "Олена", "Сергіївна", "Львів", "+380974445566", 1002, "Астма"));
    people.push_back(new Doctor(3, "Комуніцький", "Едуард", "Анатолійович", "Підгороднє", "+380976784532", "Хірург", 35));
    people.push_back(new Doctor(4, "Ковальчук", "Марія", "Олегівна", "Тернопіль", "+380978889900", "Терапевт", 12));

    std::cout << "=== Vector<Person*> (size=" << people.getSize()
              << ", capacity=" << people.getCapasity() << ") ===\n";
    for (int i = 0; i < people.getSize(); ++i) {
        std::cout << i + 1 << ". ";
        people[i]->showAction();
    }

    for (int i = 0; i < people.getSize(); ++i) {
        delete people[i];
    }

    return 0;
}