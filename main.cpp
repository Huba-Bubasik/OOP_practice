#include <iostream>
#include <windows.h>
#include "doctor.h"

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Doctor d1(201, "Мельник", "Тарас", "Васильович",
              "м. Тернопіль, вул. Степана Бандери, 42", "+380679876543",
              "Хірург", 12);
    d1.displayInfo();

    return 0;
}