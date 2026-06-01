/*
 * Лабораторна робота №1
 * Варіант 4
 * 
 * Завдання:
 * Створити один чи декілька об'єктів-текстів та продемонструвати їх
 * функціональність, застосовуючи операції над текстом.
 * 
 * Вимоги:
 * 1. Клас-рядок, який містить методи, необхідні для роботи методів 
 *    класу-контейнера.
 * 
 * 2. Клас-контейнер, який є абстракцією тексту та складається з об'єктів 
 *    класу-рядка та методів:
 *    - додавання рядка до тексту
 *    - видалення рядка з тексту
 *    - очищення тексту
 *    - отримання середньої довжини рядка
 *    - повернення відсотка голосних літер у тексті
 *    - видалення рядків, що містять заданий підрядок
 */

#include <iostream>
#include <vector>
#include <cstring>
#include <algorithm>

using namespace std;

// Клас-рядок
class String {
private:
    char* data;
    size_t length;

    void copyFrom(const char* str) {
        if (str) {
            length = strlen(str);
            data = new char[length + 1];
            strcpy(data, str);
        } else {
            data = nullptr;
            length = 0;
        }
    }

public:
    // Конструктори
    String() : data(nullptr), length(0) {
        data = new char[1];
        data[0] = '\0';
    }

    String(const char* str) {
        copyFrom(str);
    }

    String(const String& other) {
        copyFrom(other.data);
    }

    // Деструктор
    ~String() {
        delete[] data;
    }

    // Оператор присвоєння
    String& operator=(const String& other) {
        if (this != &other) {
            delete[] data;
            copyFrom(other.data);
        }
        return *this;
    }

    // Отримання довжини рядка
    size_t getLength() const {
        return length;
    }

    // Отримання C-string
    const char* c_str() const {
        return data;
    }

    // Підрахунок голосних літер (українські та латинські)
    int countVowels() const {
        int count = 0;
        const char* vowels = "aeiouAEIOUаеиіїоуюяАЕИІЇОУЮЯ";
        
        for (size_t i = 0; i < length; i++) {
            if (strchr(vowels, data[i])) {
                count++;
            }
        }
        return count;
    }

    // Пошук підрядка
    bool contains(const char* substr) const {
        return strstr(data, substr) != nullptr;
    }

    bool contains(const String& substr) const {
        return contains(substr.c_str());
    }

    // Оператор виводу
    friend ostream& operator<<(ostream& os, const String& str) {
        if (str.data) {
            os << str.data;
        }
        return os;
    }

    // Оператор порівняння
    bool operator==(const String& other) const {
        return strcmp(data, other.data) == 0;
    }
};

// Клас-контейнер (текст)
class Text {
private:
    vector<String> lines;

public:
    // Конструктор
    Text() {}

    // Додавання рядка до тексту
    void addLine(const String& line) {
        lines.push_back(line);
    }

    void addLine(const char* line) {
        lines.push_back(String(line));
    }

    // Видалення рядка з тексту за індексом
    bool removeLine(size_t index) {
        if (index < lines.size()) {
            lines.erase(lines.begin() + index);
            return true;
        }
        return false;
    }

    // Очищення тексту
    void clear() {
        lines.clear();
    }

    // Отримання кількості рядків
    size_t getLineCount() const {
        return lines.size();
    }

    // Отримання середньої довжини рядка
    double getAverageLineLength() const {
        if (lines.empty()) {
            return 0.0;
        }

        size_t totalLength = 0;
        for (const auto& line : lines) {
            totalLength += line.getLength();
        }

        return static_cast<double>(totalLength) / lines.size();
    }

    // Повернення відсотка голосних літер у тексті
    double getVowelPercentage() const {
        if (lines.empty()) {
            return 0.0;
        }

        int totalVowels = 0;
        size_t totalChars = 0;

        for (const auto& line : lines) {
            totalVowels += line.countVowels();
            totalChars += line.getLength();
        }

        if (totalChars == 0) {
            return 0.0;
        }

        return (static_cast<double>(totalVowels) / totalChars) * 100.0;
    }

    // Видалення рядків, що містять заданий підрядок
    int removeLinesContaining(const char* substr) {
        int removedCount = 0;
        
        auto it = lines.begin();
        while (it != lines.end()) {
            if (it->contains(substr)) {
                it = lines.erase(it);
                removedCount++;
            } else {
                ++it;
            }
        }
        
        return removedCount;
    }

    int removeLinesContaining(const String& substr) {
        return removeLinesContaining(substr.c_str());
    }

    // Вивід тексту
    void print() const {
        if (lines.empty()) {
            cout << "(Текст порожній)" << endl;
            return;
        }

        for (size_t i = 0; i < lines.size(); i++) {
            cout << i + 1 << ": " << lines[i] << endl;
        }
    }

    // Отримання рядка за індексом
    const String& getLine(size_t index) const {
        return lines[index];
    }
};

// Функція для виводу заголовка
void printHeader(const string& title) {
    cout << "\n========================================" << endl;
    cout << title << endl;
    cout << "========================================" << endl;
}

int main() {
    // Демонстрація роботи з класом String
    printHeader("Демонстрація класу String");
    
    String str1("Hello World");
    String str2("Привіт Україна");
    String str3;
    
    cout << "Рядок 1: " << str1 << endl;
    cout << "Довжина: " << str1.getLength() << endl;
    cout << "Кількість голосних: " << str1.countVowels() << endl;
    cout << "\nРядок 2: " << str2 << endl;
    cout << "Довжина: " << str2.getLength() << endl;
    cout << "Кількість голосних: " << str2.countVowels() << endl;

    // Створення об'єкта-тексту 1
    printHeader("Текст 1: Вірш");
    
    Text text1;
    text1.addLine("Реве та стогне Дніпр широкий");
    text1.addLine("Сердитий вітер завива");
    text1.addLine("Додолу верби гне високі");
    text1.addLine("Горами хвилю підійма");
    
    cout << "Початковий текст:" << endl;
    text1.print();
    
    cout << "\nКількість рядків: " << text1.getLineCount() << endl;
    cout << "Середня довжина рядка: " << text1.getAverageLineLength() << endl;
    cout << "Відсоток голосних літер: " << text1.getVowelPercentage() << "%" << endl;

    // Створення об'єкта-тексту 2
    printHeader("Текст 2: Програмування");
    
    Text text2;
    text2.addLine("C++ is a powerful language");
    text2.addLine("Python is easy to learn");
    text2.addLine("Java is platform independent");
    text2.addLine("JavaScript runs in browsers");
    text2.addLine("C++ supports OOP");
    
    cout << "Початковий текст:" << endl;
    text2.print();
    
    cout << "\nСтатистика:" << endl;
    cout << "Кількість рядків: " << text2.getLineCount() << endl;
    cout << "Середня довжина рядка: " << text2.getAverageLineLength() << endl;
    cout << "Відсоток голосних літер: " << text2.getVowelPercentage() << "%" << endl;

    // Видалення рядків, що містять "C++"
    printHeader("Видалення рядків з підрядком 'C++'");
    
    cout << "Видаляємо рядки, що містять 'C++'..." << endl;
    int removed = text2.removeLinesContaining("C++");
    cout << "Видалено рядків: " << removed << endl;
    
    cout << "\nТекст після видалення:" << endl;
    text2.print();
    
    cout << "\nОновлена статистика:" << endl;
    cout << "Кількість рядків: " << text2.getLineCount() << endl;
    cout << "Середня довжина рядка: " << text2.getAverageLineLength() << endl;
    cout << "Відсоток голосних літер: " << text2.getVowelPercentage() << "%" << endl;

    // Додавання рядків
    printHeader("Додавання рядків до тексту 1");
    
    text1.addLine("І блискавка степ запалила");
    text1.addLine("І гримить, і гуде в полі");
    
    cout << "Текст після додавання:" << endl;
    text1.print();
    
    cout << "\nОновлена статистика:" << endl;
    cout << "Кількість рядків: " << text1.getLineCount() << endl;
    cout << "Середня довжина рядка: " << text1.getAverageLineLength() << endl;
    cout << "Відсоток голосних літер: " << text1.getVowelPercentage() << "%" << endl;

    // Видалення рядка за індексом
    printHeader("Видалення рядка за індексом");
    
    cout << "Видаляємо рядок №3..." << endl;
    if (text1.removeLine(2)) {
        cout << "Рядок успішно видалено" << endl;
    }
    
    cout << "\nТекст після видалення:" << endl;
    text1.print();

    // Створення третього тексту для демонстрації очищення
    printHeader("Текст 3: Демонстрація очищення");
    
    Text text3;
    text3.addLine("Перший рядок");
    text3.addLine("Другий рядок");
    text3.addLine("Третій рядок");
    
    cout << "Текст перед очищенням:" << endl;
    text3.print();
    
    cout << "\nОчищення тексту..." << endl;
    text3.clear();
    
    cout << "\nТекст після очищення:" << endl;
    text3.print();
    
    cout << "\nКількість рядків після очищення: " << text3.getLineCount() << endl;

    // Фінальна демонстрація
    printHeader("Фінальний стан текстів");
    
    cout << "Текст 1 (" << text1.getLineCount() << " рядків):" << endl;
    text1.print();
    
    cout << "\nТекст 2 (" << text2.getLineCount() << " рядків):" << endl;
    text2.print();

    return 0;
}
