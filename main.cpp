#include <iostream>
#include <windows.h>
#include "person.h"
#include "patient.h"
#include "doctor.h"

int showMenu() {
    int choice = 0;
    while (true) {
        std::cout << "Оберіть тип об'єкта для створення:\n"
                  << "1 - Пацієнт (Patient)\n"
                  << "2 - Лікар (Doctor)\n"
                  << "Ваш вибір: ";

        if (std::cin >> choice && (choice == 1 || choice == 2)) {
            return choice;
        }

        if (std::cin.eof()) {
            return 0;
        }

        std::cout << "Некоректний вибір! Введіть 1 або 2.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    const int SIZE = 3;
    Person* people[SIZE] = { nullptr };

    std::cout << "=== Заповнення масиву об'єктів (" << SIZE << " елементи) ===\n";

    for (int i = 0; i < SIZE; ++i) {
        std::cout << "\n--- Елемент №" << (i + 1) << " ---\n";

        int choice = showMenu();
        if (choice == 0) {
            for (int j = 0; j < i; ++j) {
                delete people[j];
            }
            return 0;
        }

        if (choice == 1) {
            people[i] = new Patient();
        } else {
            people[i] = new Doctor();
        }

        people[i]->inputFromConsole();
    }

    std::cout << "\n=== Інформація про створені об'єкти ===\n";
    for (int i = 0; i < SIZE; ++i) {
        std::cout << "\n--- Об'єкт №" << (i + 1) << " ---\n";
        people[i]->displayInfo();
        people[i]->showAction();
    }

    for (int i = 0; i < SIZE; ++i) {
        delete people[i];
    }

    return 0;
}