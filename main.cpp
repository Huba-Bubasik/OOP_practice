#include <iostream>
#include <windows.h>
#include "patient.h"

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Patient object1, object2, object3;
    std::cin >> object1 >> object2 >> object3;

    object1.displayInfo();
    object2.displayInfo();
    object3.displayInfo();

    return 0;
}