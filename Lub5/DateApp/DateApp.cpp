#include <iostream>
#include <clocale>
#include <windows.h>
#include "Date.h"

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "=== Демонстрація статичної бібліотеки DateLib ===\n\n";

    Date d1;
    Date d2(2024, 2, 28);
    Date d3("2024.03.05");
    Date d4(d2);

    std::cout << "d1: "; d1.Display();
    std::cout << "d2: "; d2.Display();
    std::cout << "d3: "; d3.Display();
    std::cout << "d4 (копія d2): "; d4.Display();

    std::cout << "\nРізниця між d2 та d3: " << d2.daysBetween(d3) << " дн.\n";

    return 0;
}
