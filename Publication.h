#pragma once
#include <iostream>
#include <fstream>
#include "Exception.h"

// Абстрактный базовый класс Печатное издание
class Publication {
protected:
    char* fullName;       // ФИО автора
    char** works;         // Динамический массив строк под произведения
    int worksCount;       // Сколько сейчас произведений

    // Вспомогательные методы, чтобы удобно копировать строки и чистить память
    char* copyStr(const char* src) const;
    void clearWorks();

public:
    Publication();
    Publication(const char* name, char** w, int count);
    Publication(const Publication& other);
    virtual ~Publication();

    // Геттеры и сеттеры для общих полей
    const char* getFullName() const;
    void setFullName(const char* name);

    int getWorksCount() const;
    const char* getWork(int index) const;
    void setWorks(char** w, int count);
    void addWork(const char* work);

    // Виртуальные методы, которые каждый наследник реализует по-своему
    virtual void inputFromConsole() = 0;
    virtual void editFromConsole() = 0;
    virtual void print(std::ostream& out) const = 0;
    virtual void saveToFile(std::ofstream& out) const = 0;
    virtual void loadFromFile(std::ifstream& in) = 0;
    virtual int getType() const = 0; // 1 - поэт, 2 - романист, 3 - фантаст

    // Перегрузка оператора вывода в поток
    friend std::ostream& operator<<(std::ostream& out, const Publication& pub);
};
