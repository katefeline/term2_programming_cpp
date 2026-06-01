/*
 * Лабораторна робота №2
 * Варіант 4
 * 
 * Тема: Перевантаження операцій та операторів в С++
 * 
 * Завдання:
 * Описати клас Вектор з координатами кінця вектору.
 * 
 * Вимоги до класу:
 * - конструктор за умовчанням
 * - конструктор з параметрами
 * - конструктор копіювання
 * - метод обчислення довжини вектору
 * - методи отримання даних вектору
 * - перевантаження операторів множення та віднімання
 * 
 * Програма повинна:
 * 1. Описати клас та три об'єкти V1, V2, V3, використовуючи різні конструктори
 * 2. Збільшити у 2 рази об'єкт V3
 * 3. Відняти з об'єкта V3 об'єкт V2 і результат помістити до об'єкта V1
 * 4. Вивести результат дій на екран
 */

#include <iostream>
#include <cmath>

using namespace std;

class Vector {
private:
    double x;  // координата x кінця вектору
    double y;  // координата y кінця вектору

public:
    // Конструктор за замовчуванням
    Vector() {
        x = 0.0;
        y = 0.0;
        cout << "Викликано конструктор за замовчуванням" << endl;
    }

    // Конструктор з параметрами
    Vector(double x_val, double y_val) {
        x = x_val;
        y = y_val;
        cout << "Викликано конструктор з параметрами" << endl;
    }

    // Конструктор копіювання
    Vector(const Vector& other) {
        x = other.x;
        y = other.y;
        cout << "Викликано конструктор копіювання" << endl;
    }

    // Метод обчислення довжини вектору
    double getLength() const {
        return sqrt(x * x + y * y);
    }

    // Методи отримання даних вектору
    double getX() const {
        return x;
    }

    double getY() const {
        return y;
    }

    // Перевантаження оператора віднімання
    Vector operator-(const Vector& other) const {
        Vector result;
        result.x = x - other.x;
        result.y = y - other.y;
        return result;
    }

    // Перевантаження оператора множення на скаляр
    Vector operator*(double scalar) const {
        Vector result;
        result.x = x * scalar;
        result.y = y * scalar;
        return result;
    }

    // Перевантаження оператора присвоєння
    Vector& operator=(const Vector& other) {
        if (this != &other) {
            x = other.x;
            y = other.y;
        }
        return *this;
    }

    // Метод виводу вектору
    void print() const {
        cout << "Вектор(" << x << ", " << y << ")";
        cout << ", довжина = " << getLength() << endl;
    }
};

int main() {
    cout << "=== Лабораторна робота №2. Варіант 4 ===" << endl;
    cout << "=== Перевантаження операторів для класу Vector ===" << endl;
    cout << endl;

    // Створення трьох об'єктів різними конструкторами
    cout << "--- Створення об'єктів ---" << endl;
    
    Vector V1;  // конструктор за умовчанням
    cout << "V1: ";
    V1.print();
    cout << endl;

    Vector V2(3.0, 4.0);  // конструктор з параметрами
    cout << "V2: ";
    V2.print();
    cout << endl;

    Vector V3(5.0, 12.0);  // конструктор з параметрами
    cout << "V3: ";
    V3.print();
    cout << endl;

    // Збільшення V3 у 2 рази
    cout << "--- Збільшення V3 у 2 рази ---" << endl;
    V3 = V3 * 2;
    cout << "V3 після множення на 2: ";
    V3.print();
    cout << endl;

    // Віднімання V2 від V3 і присвоєння результату V1
    cout << "--- Обчислення V1 = V3 - V2 ---" << endl;
    V1 = V3 - V2;
    cout << "V1 = V3 - V2: ";
    V1.print();
    cout << endl;

    // Вивід результатів
    cout << "=== Фінальні значення векторів ===" << endl;
    cout << "V1: ";
    V1.print();
    cout << "V2: ";
    V2.print();
    cout << "V3: ";
    V3.print();

    return 0;
}
