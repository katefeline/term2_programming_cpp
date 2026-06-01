/*
 * Лабораторна робота №4
 * Варіант 4
 * 
 * Тема: Поліморфізм та віртуальні функції в С++
 * 
 * Завдання:
 * Описати класи, об'єкти цих класів; обчислити та вивести довжину;
 * вивести оброблені рядки, використовуючи поліморфізм 
 * (вказівник/посилання базового класу)
 * 
 * Базовий клас "Рядки":
 * - віртуальні функції обчислення довжини і вставки символу
 * 
 * Похідний клас "Великі літери":
 * - значення рядка
 * - конструктор з параметром
 * - віртуальні функції обчислення довжини і вставки через символ символу '/'
 * 
 * Похідний клас "Малі літери":
 * - значення рядка
 * - конструктор з параметром
 * - віртуальні функції обчислення довжини і вставки через символ символу '\'
 */

#include <iostream>
#include <string>
#include <cctype>

using namespace std;

// Базовий клас "Рядки"
class StringBase {
protected:
    string value;

public:
    // Конструктор
    StringBase(string str = "") : value(str) {
        cout << "Викликано конструктор базового класу StringBase" << endl;
    }

    // Віртуальний деструктор
    virtual ~StringBase() {
        cout << "Викликано деструктор базового класу StringBase" << endl;
    }

    // Віртуальна функція обчислення довжини
    virtual int getLength() const {
        return value.length();
    }

    // Віртуальна функція вставки символу
    virtual string insertCharacter() const {
        return value;
    }

    // Виведення рядка
    virtual void print() const {
        cout << "Рядок: " << value << endl;
        cout << "Довжина: " << getLength() << endl;
    }
};

// Похідний клас "Великі літери"
class UpperCase : public StringBase {
public:
    // Конструктор з параметром
    UpperCase(string str) : StringBase(str) {
        // Перетворюємо всі літери на великі
        for (int i = 0; i < value.length(); i++) {
            value[i] = toupper(value[i]);
        }
        cout << "Викликано конструктор класу UpperCase" << endl;
    }

    // Деструктор
    ~UpperCase() {
        cout << "Викликано деструктор класу UpperCase" << endl;
    }

    // Віртуальна функція обчислення довжини
    int getLength() const override {
        return value.length();
    }

    // Віртуальна функція вставки символу '/' через символ
    string insertCharacter() const override {
        string result = "";
        for (int i = 0; i < value.length(); i++) {
            result += value[i];
            if (i < value.length() - 1) {
                result += '/';
            }
        }
        return result;
    }

    // Виведення рядка
    void print() const override {
        cout << "Рядок з великими літерами: " << value << endl;
        cout << "Довжина: " << getLength() << endl;
        cout << "З вставкою '/': " << insertCharacter() << endl;
    }
};

// Похідний клас "Малі літери"
class LowerCase : public StringBase {
public:
    // Конструктор з параметром
    LowerCase(string str) : StringBase(str) {
        // Перетворюємо всі літери на малі
        for (int i = 0; i < value.length(); i++) {
            value[i] = tolower(value[i]);
        }
        cout << "Викликано конструктор класу LowerCase" << endl;
    }

    // Деструктор
    ~LowerCase() {
        cout << "Викликано деструктор класу LowerCase" << endl;
    }

    // Віртуальна функція обчислення довжини
    int getLength() const override {
        return value.length();
    }

    // Віртуальна функція вставки символу '\' через символ
    string insertCharacter() const override {
        string result = "";
        for (int i = 0; i < value.length(); i++) {
            result += value[i];
            if (i < value.length() - 1) {
                result += '\\';
            }
        }
        return result;
    }

    // Виведення рядка
    void print() const override {
        cout << "Рядок з малими літерами: " << value << endl;
        cout << "Довжина: " << getLength() << endl;
        cout << "З вставкою '\\': " << insertCharacter() << endl;
    }
};

int main() {
    cout << "=== Лабораторна робота №4. Варіант 4 ===" << endl;
    cout << "=== Поліморфізм та віртуальні функції ===" << endl;
    cout << endl;

    // Створення об'єктів
    cout << "--- Створення об'єктів ---" << endl;
    UpperCase upper("Hello World");
    cout << endl;
    
    LowerCase lower("PROGRAMMING");
    cout << endl;

    // Виведення об'єктів безпосередньо
    cout << "--- Виведення об'єктів безпосередньо ---" << endl;
    upper.print();
    cout << endl;
    lower.print();
    cout << endl;

    // Використання поліморфізму через вказівники базового класу
    cout << "--- Використання поліморфізму (вказівники) ---" << endl;
    StringBase* ptr1 = &upper;
    StringBase* ptr2 = &lower;

    cout << "Через вказівник ptr1 (UpperCase):" << endl;
    ptr1->print();
    cout << endl;

    cout << "Через вказівник ptr2 (LowerCase):" << endl;
    ptr2->print();
    cout << endl;

    // Використання поліморфізму через посилання базового класу
    cout << "--- Використання поліморфізму (посилання) ---" << endl;
    StringBase& ref1 = upper;
    StringBase& ref2 = lower;

    cout << "Через посилання ref1 (UpperCase):" << endl;
    cout << "Довжина: " << ref1.getLength() << endl;
    cout << "Оброблений рядок: " << ref1.insertCharacter() << endl;
    cout << endl;

    cout << "Через посилання ref2 (LowerCase):" << endl;
    cout << "Довжина: " << ref2.getLength() << endl;
    cout << "Оброблений рядок: " << ref2.insertCharacter() << endl;
    cout << endl;

    // Додатковий приклад з масивом вказівників
    cout << "--- Масив вказівників базового класу ---" << endl;
    StringBase* objects[3];
    objects[0] = new UpperCase("C++");
    cout << endl;
    objects[1] = new LowerCase("JAVA");
    cout << endl;
    objects[2] = new UpperCase("python");
    cout << endl;

    for (int i = 0; i < 3; i++) {
        cout << "Об'єкт " << i + 1 << ":" << endl;
        objects[i]->print();
        cout << endl;
    }

    // Звільнення пам'яті
    cout << "--- Звільнення пам'яті ---" << endl;
    for (int i = 0; i < 3; i++) {
        delete objects[i];
    }

    cout << endl << "--- Кінець програми ---" << endl;
    
    return 0;
}
