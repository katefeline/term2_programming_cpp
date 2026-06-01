/*
 * Лабораторна робота №3
 * Варіант 4
 * 
 * Тема: Наслідування класів в С++
 * 
 * Завдання:
 * Описати класи, об'єкт похідного класу; вивести дані об'єкта;
 * обчислити і вивести довжину та кут з віссю ОX
 * 
 * Базовий клас "Лінії":
 * - координати початку та кінця
 * - конструктор з параметрами
 * - метод обчислення довжини лінії
 * 
 * Похідний клас "Відрізки":
 * - конструктор з параметрами
 * - метод обчислення кута між відрізком та віссю ОХ
 * - методи отримання даних об'єкту
 */

#include <iostream>
#include <cmath>

using namespace std;

// Базовий клас Лінії
class Line {
protected:
    double x1, y1;  // координати початку
    double x2, y2;  // координати кінця

public:
    // Конструктор з параметрами
    Line(double x1_val, double y1_val, double x2_val, double y2_val) {
        x1 = x1_val;
        y1 = y1_val;
        x2 = x2_val;
        y2 = y2_val;
        cout << "Викликано конструктор базового класу Line" << endl;
    }

    // Метод обчислення довжини лінії
    double getLength() const {
        return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
    }

    // Виведення даних
    void print() const {
        cout << "Початок: (" << x1 << ", " << y1 << ")" << endl;
        cout << "Кінець: (" << x2 << ", " << y2 << ")" << endl;
    }
};

// Похідний клас Відрізки
class Segment : public Line {
public:
    // Конструктор з параметрами
    Segment(double x1_val, double y1_val, double x2_val, double y2_val) 
        : Line(x1_val, y1_val, x2_val, y2_val) {
        cout << "Викликано конструктор похідного класу Segment" << endl;
    }

    // Метод обчислення кута між відрізком та віссю ОХ (у градусах)
    double getAngleWithOX() const {
        double dx = x2 - x1;
        double dy = y2 - y1;
        double angle_rad = atan2(dy, dx);  // кут у радіанах
        double angle_deg = angle_rad * 180.0 / M_PI;  // кут у градусах
        return angle_deg;
    }

    // Методи отримання даних об'єкту
    double getX1() const { return x1; }
    double getY1() const { return y1; }
    double getX2() const { return x2; }
    double getY2() const { return y2; }

    // Вивід повної інформації про відрізок
    void printSegment() const {
        cout << "=== Дані відрізка ===" << endl;
        print();
        cout << "Довжина: " << getLength() << endl;
        cout << "Кут з віссю OX: " << getAngleWithOX() << " градусів" << endl;
    }
};

int main() {
    cout << "=== Лабораторна робота №3. Варіант 4 ===" << endl;
    cout << "=== Наслідування класів ===" << endl;
    cout << endl;

    // Створення об'єкта похідного класу
    cout << "--- Створення об'єкта відрізка ---" << endl;
    Segment seg1(0, 0, 3, 4);
    cout << endl;

    // Вивід даних об'єкта
    seg1.printSegment();
    cout << endl;

    // Створення ще кількох відрізків для демонстрації
    cout << "--- Приклад 2: Горизонтальний відрізок ---" << endl;
    Segment seg2(1, 2, 5, 2);
    seg2.printSegment();
    cout << endl;

    cout << "--- Приклад 3: Вертикальний відрізок ---" << endl;
    Segment seg3(3, 1, 3, 6);
    seg3.printSegment();
    cout << endl;

    cout << "--- Приклад 4: Діагональний відрізок ---" << endl;
    Segment seg4(-2, -2, 2, 2);
    seg4.printSegment();

    return 0;
}
