#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include "person.h"
#include "patient.h"
#include "doctor.h"

void printIntVector(const std::string& label, const std::vector<int>& vec) {
    std::cout << label;
    for (std::vector<int>::const_iterator it = vec.begin(); it != vec.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";
}

int showMenu() {
    int choice = -1;
    while (true) {
        std::cout << "\nОберіть тип об'єкта (1 - Пацієнт, 2 - Лікар, 0 - Завершити): ";
        if (std::cin >> choice && (choice == 0 || choice == 1 || choice == 2)) {
            return choice;
        }
        if (std::cin.eof()) {
            return 0;
        }
        std::cout << "Некоректний вибір! Введіть 1, 2 або 0.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // 1. Два вектори цілих чисел (10 непарних через індекс, 10 парних через ітератор)
    const int N = 10;
    std::vector<int> oddVec(N);
    for (int i = 0; i < N; ++i) {
        int val;
        do {
            val = (std::rand() % 45) * 2 + 1;
        } while (i > 0 && std::abs(val - oddVec[i - 1]) == 2);
        oddVec[i] = val;
    }

    std::vector<int> evenVec(N);
    int prevEven = -10;
    for (std::vector<int>::iterator it = evenVec.begin(); it != evenVec.end(); ++it) {
        int val;
        do {
            val = (std::rand() % 45 + 1) * 2;
        } while (std::abs(val - prevEven) == 2);
        *it = val;
        prevEven = val;
    }

    // 2. Сортування (std::sort) та об'єднання (std::merge) у третій вектор
    std::sort(oddVec.begin(), oddVec.end());
    std::sort(evenVec.begin(), evenVec.end());

    std::vector<int> mergedVec(oddVec.size() + evenVec.size());
    std::merge(oddVec.begin(), oddVec.end(), evenVec.begin(), evenVec.end(), mergedVec.begin());

    std::cout << "=== Робота з std::vector<int> та алгоритмами STL ===\n";
    printIntVector("1-й вектор (непарні, sort): ", oddVec);
    printIntVector("2-й вектор (парні, sort):   ", evenVec);
    printIntVector("3-й вектор (std::merge):    ", mergedVec);

    // 3. Заповнення std::vector<Person*> через інтерактивне меню
    std::vector<Person*> people1;
    std::cout << "\n=== Заповнення вектора std::vector<Person*> ===\n";
    while (true) {
        int choice = showMenu();
        if (choice == 0) {
            break;
        }

        Person* obj = nullptr;
        if (choice == 1) {
            obj = new Patient();
        } else {
            obj = new Doctor();
        }
        obj->inputFromConsole();
        people1.push_back(obj);
    }

    // 4. Копіювання вектора та фільтрація підкласів
    std::vector<Person*> people2 = people1;

    // З першого вектора видаляємо елементи першого підкласу (Patient)
    for (std::vector<Person*>::iterator it = people1.begin(); it != people1.end(); ) {
        if (dynamic_cast<Patient*>(*it) != nullptr) {
            it = people1.erase(it);
        } else {
            ++it;
        }
    }

    // З другого вектора видаляємо елементи другого підкласу (Doctor)
    for (std::vector<Person*>::iterator it = people2.begin(); it != people2.end(); ) {
        if (dynamic_cast<Doctor*>(*it) != nullptr) {
            it = people2.erase(it);
        } else {
            ++it;
        }
    }

    std::cout << "\n=== Вектор 1 (після видалення Patient) ===\n";
    if (people1.empty()) {
        std::cout << "(порожньо)\n";
    } else {
        for (size_t i = 0; i < people1.size(); ++i) {
            std::cout << i + 1 << ". ";
            people1[i]->showAction();
        }
    }

    std::cout << "\n=== Вектор 2 (після видалення Doctor) ===\n";
    if (people2.empty()) {
        std::cout << "(порожньо)\n";
    } else {
        for (size_t i = 0; i < people2.size(); ++i) {
            std::cout << i + 1 << ". ";
            people2[i]->showAction();
        }
    }

    // Звільнення виділеної пам'яті
    for (size_t i = 0; i < people1.size(); ++i) {
        delete people1[i];
    }
    for (size_t i = 0; i < people2.size(); ++i) {
        delete people2[i];
    }

    return 0;
}