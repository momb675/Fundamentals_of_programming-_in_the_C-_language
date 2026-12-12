#include <iostream>
#include <iomanip>
#include <string>

// Псевдоним для указателя на функцию
using Operation = double (*)(double, double);

// Четыре арифметические функции
double add(double a, double b) { return a + b; }
double subtract(double a, double b) { return a - b; }
double multiply(double a, double b) { return a * b; }
double divide(double a, double b) { return a / b; }

// Функция выбора операции
Operation selectOperation(int mode) {
    Operation ops[4] = { add, subtract, multiply, divide };
    if (mode >= 1 && mode <= 4) {
        return ops[mode - 1]; 
    }
    return nullptr;
}

// Функция вычисления (callback)
double calculate(double a, double b, Operation op) {
    return op(a, b);
}

int main() {
    // Доп. задание: массив для истории
    double history[10]{};
    int histCount = 0;

    std::cout << "1 - Add, 2 - Subtract, 3 - Multiply, 4 - Divide, 5 - History, 0 - Exit\n";

    int mode{};
    while (std::cin >> mode) {
        if (mode == 0) {
            std::cout << "Bye\n";
            break;
        }

        // Обработка истории (до selectOperation)
        if (mode == 5) {
            if (histCount == 0) {
                std::cout << "Empty\n";
            }
            else {
                for (int i = 0; i < histCount; ++i) {
                    if (i > 0) std::cout << " ";
                    std::cout << std::fixed << std::setprecision(2) << history[i];
                }
                std::cout << "\n";
            }
            continue; // Переходим к следующей команде
        }

        // Получаем указатель на функцию
        Operation op = selectOperation(mode);

        // Если команда неверная
        if (op == nullptr) {
            std::cout << "Invalid command\n";
            continue;
        }

        // Считываем операнды
        double a{}, b{};
        std::cin >> a >> b;

        // Проверка деления на ноль
        if (mode == 4 && b == 0.0) {
            std::cout << "Division by zero\n";
            continue;
        }

        // Вычисление и вывод
        double result = calculate(a, b, op);
        std::cout << "Result: " << std::fixed << std::setprecision(2) << result << "\n";

        // Сохранение в историю
        if (histCount < 10) {
            history[histCount] = result;
            histCount++;
        }
    }

    return 0;
}
