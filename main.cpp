#include <iostream>
#include "Note.h"

int main()
{
    setlocale(LC_ALL, "Russian");

    Note n1("Иванов", "Иван", "1234567", 15, 3, 1995);
    Note n2("Петров", "Пётр", "7654321", 20, 7, 1990);

    std::cout << "\nСозданные записи:\n";
    std::cout << n1 << "\n";
    std::cout << n2 << "\n";

    return 0;
}