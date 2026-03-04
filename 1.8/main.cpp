#include "Calculator.h"
#include <iostream>

using namespace std;

int main() {
    setlocale(LC_ALL, "ukr");

    cout << "===== Демонстрація роботи одиничного об'єкта =====" << endl;
    Calculator calc;

    calc.Read();

    cout << "\n===== Виведення даних об'єкта =====" << endl;
    // Демонстрація Display та toString
    calc.Display();

    cout << "\n===== Результати арифметичних операцій =====" << endl;
    cout << "Додавання: " << calc.Add().toString() << endl;
    cout << "Віднімання: " << calc.Sub().toString() << endl;
    cout << "Множення: " << calc.Mul().toString() << endl;

    cout << "\n===== Результати операцій порівняння =====" << endl;
    if (calc.IsEqual()) cout << "Операнди рівні." << endl;
    else if (calc.IsGreater()) cout << "Операнд 1 БІЛЬШИЙ за Операнд 2." << endl;
    else if (calc.IsLess()) cout << "Операнд 1 МЕНШИЙ за Операнд 2." << endl;

    cout << "\n===== Демонстрація роботи з масивом об'єктів =====" << endl;
    // масив з 2 калькуляторів
    Calculator arr[2];

    // Ініціалізуємо їх за допомогою методу Init
    Calculator::Fraction f1, f2, f3, f4;
    f1.Init(0, 10, 5000); // 10.5000
    f2.Init(0, 5, 0);     // 5.0000
    arr[0].Init(f1, f2);

    f3.Init(0, 100, 1234); // 100.1234
    f4.Init(0, 20, 0);     // 20.0000
    arr[1].Init(f3, f4);

    for (int i = 0; i < 2; i++) {
        cout << "\nКалькулятор " << i + 1 << ":" << endl;
        arr[i].Display();
        cout << "Сума: " << arr[i].Add().toString() << endl;
    }

    return 0;
}