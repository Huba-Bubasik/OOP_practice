#include <iostream>
#include <list>
#include <map>
#include <algorithm>
#include <iterator>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include "person.h"
#include "patient.h"
#include "doctor.h"

void printIntList(const std::string& label, const std::list<int>& lst) {
    std::cout << label;
    for (std::list<int>::const_iterator it = lst.begin(); it != lst.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";
}

int showMainMenu() {
    int choice = -1;
    while (true) {
        std::cout << "\n=== Меню std::map<int, Person*> ===\n"
                  << "1 - Додати об'єкт (Patient / Doctor)\n"
                  << "2 - Знайти та вивести об'єкт за ID\n"
                  << "3 - Вивести всі об'єкти з контейнера\n"
                  << "0 - Завершити роботу\n"
                  << "Ваш вибір: ";
        if (std::cin >> choice && choice >= 0 && choice <= 3) {
            return choice;
        }
        if (std::cin.eof()) {
            return 0;
        }
        std::cout << "Некоректний вибір! Введіть число від 0 до 3.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

int showTypeMenu() {
    int type = 0;
    while (true) {
        std::cout << "Оберіть тип об'єкта (1 - Пацієнт, 2 - Лікар): ";
        if (std::cin >> type && (type == 1 || type == 2)) {
            return type;
        }
        std::cout << "Некоректний вибір! Введіть 1 або 2.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // 1. Два контейнери std::list<int> (10 непарних та 10 парних через ітератор)
    const int N = 10;
    std::list<int> oddList;
    int prevOdd = -10;
    for (int i = 0; i < N; ++i) {
        int val;
        do {
            val = (std::rand() % 45) * 2 + 1;
        } while (std::abs(val - prevOdd) == 2);
        oddList.push_back(val);
        prevOdd = val;
    }

    std::list<int> evenList(N);
    int prevEven = -10;
    for (std::list<int>::iterator it = evenList.begin(); it != evenList.end(); ++it) {
        int val;
        do {
            val = (std::rand() % 45 + 1) * 2;
        } while (std::abs(val - prevEven) == 2);
        *it = val;
        prevEven = val;
    }

    // 2. Сортування списків та об'єднання через std::merge() у третій std::list
    oddList.sort();
    evenList.sort();

    std::list<int> mergedList;
    std::merge(oddList.begin(), oddList.end(),
               evenList.begin(), evenList.end(),
               std::back_inserter(mergedList));

    std::cout << "=== Робота з std::list<int> та алгоритмом std::merge ===\n";
    printIntList("1-й список (непарні, sort): ", oddList);
    printIntList("2-й список (парні, sort):   ", evenList);
    printIntList("3-й список (std::merge):    ", mergedList);

    // 3. Асоціативний контейнер std::map<int, Person*> (ключ - ID, значення - Person*)
    std::map<int, Person*> peopleMap;

    while (true) {
        int choice = showMainMenu();
        if (choice == 0) {
            break;
        } else if (choice == 1) {
            int type = showTypeMenu();
            Person* obj = nullptr;
            if (type == 1) {
                obj = new Patient();
            } else {
                obj = new Doctor();
            }
            obj->inputFromConsole();

            int id = obj->getId();
            if (peopleMap.count(id) > 0) {
                delete peopleMap[id];
            }
            peopleMap[id] = obj;
            std::cout << "Об'єкт успішно додано у std::map з ключем ID = " << id << ".\n";
        } else if (choice == 2) {
            int searchId = 0;
            std::cout << "Введіть ID об'єкта для пошуку: ";
            std::cin >> searchId;

            std::map<int, Person*>::iterator it = peopleMap.find(searchId);
            if (it != peopleMap.end()) {
                std::cout << "\n--- Знайдений об'єкт (ID = " << it->first << ") ---\n";
                it->second->displayInfo();
                it->second->showAction();
            } else {
                std::cout << "Об'єкт з ID = " << searchId << " у контейнері не знайдено.\n";
            }
        } else if (choice == 3) {
            if (peopleMap.empty()) {
                std::cout << "Контейнер std::map порожній.\n";
            } else {
                std::cout << "\n--- Усі об'єкти у std::map (" << peopleMap.size() << " шт.) ---\n";
                for (std::map<int, Person*>::const_iterator it = peopleMap.begin(); it != peopleMap.end(); ++it) {
                    std::cout << "[Ключ ID: " << it->first << "] ";
                    it->second->showAction();
                }
            }
        }
    }

    // Звільнення виділеної динамічної пам'яті
    for (std::map<int, Person*>::iterator it = peopleMap.begin(); it != peopleMap.end(); ++it) {
        delete it->second;
    }

    return 0;
}