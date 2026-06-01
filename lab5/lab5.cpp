/*
 * Лабораторна робота №5
 * Варіант 4
 * 
 * Тема: Обробка виняткових ситуацій в С++
 * 
 * Завдання:
 * Створити клас що представляє собою вираз: (2*c - d/23) / ln(1 - a/4)
 * Створити масив об'єктів; обчислити вираз для кожного об'єкта, 
 * вивести результат
 * 
 * Клас-вираз:
 * - Змінні - операнди виразу (a, c, d)
 * - Конструктори
 * - Методи встановлення значень об'єкта
 * - Метод обчислення виразу з обробкою виняткових ситуацій
 * - Методи отримання значення об'єкта
 * 
 * Виняткові ситуації:
 * - Логарифм від нуля або від'ємного числа (1 - a/4 <= 0)
 * - Ділення на нуль (знаменник = 0)
 */

#include <iostream>
#include <cmath>
#include <string>

using namespace std;

// Клас-вираз
class Expression {
private:
    double a;  // операнд a
    double c;  // операнд c
    double d;  // операнд d
    double result;  // результат обчислення

public:
    // Конструктор за замовчуванням
    Expression() : a(0), c(0), d(0), result(0) {
        cout << "Конструктор за замовчуванням" << endl;
    }

    // Конструктор з параметрами
    Expression(double a_val, double c_val, double d_val) 
        : a(a_val), c(c_val), d(d_val), result(0) {
        cout << "Конструктор з параметрами (a=" << a << ", c=" << c << ", d=" << d << ")" << endl;
    }

    // Методи встановлення значень
    void setA(double val) { a = val; }
    void setC(double val) { c = val; }
    void setD(double val) { d = val; }
    
    void setValues(double a_val, double c_val, double d_val) {
        a = a_val;
        c = c_val;
        d = d_val;
    }

    // Методи отримання значень
    double getA() const { return a; }
    double getC() const { return c; }
    double getD() const { return d; }
    double getResult() const { return result; }

    // Метод обчислення виразу: (2*c - d/23) / ln(1 - a/4)
    double calculate() {
        try {
            // Обчислюємо аргумент логарифма
            double log_arg = 1 - a / 4;
            
            // Перевірка на коректність аргументу логарифма
            if (log_arg <= 0) {
                throw string("Помилка: аргумент логарифма <= 0 (1 - a/4 = " + 
                           to_string(log_arg) + ")");
            }

            // Обчислюємо знаменник
            double denominator = log(log_arg);
            
            // Перевірка на ділення на нуль
            if (fabs(denominator) < 1e-10) {
                throw string("Помилка: ділення на нуль (знаменник = " + 
                           to_string(denominator) + ")");
            }

            // Обчислюємо чисельник
            double numerator = 2 * c - d / 23;

            // Обчислюємо результат
            result = numerator / denominator;
            
            return result;

        } catch (const string& error) {
            cout << "Виняткова ситуація: " << error << endl;
            throw;  // передаємо виняток далі
        }
    }

    // Метод виведення даних
    void print() const {
        cout << "Операнди: a=" << a << ", c=" << c << ", d=" << d << endl;
    }

    // Метод виведення результату
    void printResult() const {
        cout << "Вираз: (2*" << c << " - " << d << "/23) / ln(1 - " << a << "/4)" << endl;
        cout << "Результат: " << result << endl;
    }
};

int main() {
    cout << "=== Лабораторна робота №5. Варіант 4 ===" << endl;
    cout << "=== Обробка виняткових ситуацій ===" << endl;
    cout << "Вираз: (2*c - d/23) / ln(1 - a/4)" << endl;
    cout << endl;

    // Створення масиву об'єктів
    const int SIZE = 5;
    Expression expressions[SIZE] = {
        Expression(1, 5, 10),      // нормальні значення
        Expression(2, 8, 15),      // нормальні значення
        Expression(4, 10, 20),     // a/4 = 1, log(0) - помилка!
        Expression(-2, 7, 12),     // нормальні значення
        Expression(5, 6, 18)       // a/4 > 1, log(від'ємне) - помилка!
    };

    cout << "--- Обчислення виразів для масиву об'єктів ---" << endl;
    cout << endl;

    // Обчислення виразу для кожного об'єкта
    for (int i = 0; i < SIZE; i++) {
        cout << "Об'єкт " << i + 1 << ":" << endl;
        expressions[i].print();
        
        try {
            double result = expressions[i].calculate();
            expressions[i].printResult();
            cout << "✓ Обчислення успішне" << endl;
        } catch (const string& error) {
            cout << "✗ Обчислення неможливе" << endl;
        }
        
        cout << endl;
    }

    // Додатковий приклад з введенням даних
    cout << "--- Введення власних значень ---" << endl;
    Expression customExpr;
    double a, c, d;
    
    cout << "Введіть значення a: ";
    cin >> a;
    cout << "Введіть значення c: ";
    cin >> c;
    cout << "Введіть значення d: ";
    cin >> d;
    
    customExpr.setValues(a, c, d);
    
    try {
        cout << "\nОбчислення виразу..." << endl;
        customExpr.print();
        double result = customExpr.calculate();
        customExpr.printResult();
        cout << "✓ Обчислення успішне" << endl;
    } catch (const string& error) {
        cout << "✗ Обчислення неможливе через виняткову ситуацію" << endl;
    }

    // Демонстрація різних випадків
    cout << "\n--- Демонстрація обробки помилок ---" << endl;
    
    cout << "\n1. Випадок: a = 4 (логарифм від нуля)" << endl;
    Expression expr1(4, 5, 10);
    try {
        expr1.calculate();
    } catch (const string& error) {
        cout << "Помилка оброблена успішно" << endl;
    }

    cout << "\n2. Випадок: a = 8 (логарифм від від'ємного числа)" << endl;
    Expression expr2(8, 5, 10);
    try {
        expr2.calculate();
    } catch (const string& error) {
        cout << "Помилка оброблена успішно" << endl;
    }

    cout << "\n3. Випадок: коректні значення a = 1, c = 10, d = 46" << endl;
    Expression expr3(1, 10, 46);
    try {
        expr3.calculate();
        expr3.printResult();
        cout << "Обчислення успішне" << endl;
    } catch (const string& error) {
        cout << "Помилка: " << error << endl;
    }

    return 0;
}
