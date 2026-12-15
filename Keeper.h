#pragma once
#include "Publication.h"
#include "Poet.h"
#include "Novelist.h"
#include "SciFiWriter.h"

// Контейнер Keeper для хранения указателей на объекты и работы с файлами
class Keeper {
private:
    Publication** items; // Динамический массив указателей на базовый класс
    int size;            // Текущее количество элементов
    int capacity;        // Выделенная вместимость массива

    void resize(int newCapacity);
    void clear();

public:
    Keeper();
    Keeper(int initialCapacity);
    Keeper(const Keeper& other);
    ~Keeper();

    int getSize() const;
    Publication* operator[](int index) const;

    // Перегруженные операторы для добавления и удаления
    Keeper& operator+=(Publication* item);
    Keeper& operator-=(int index);

    void printAll() const;
    void editItem(int index);

    // Сохранение и восстановление из файла
    void saveToFile(const char* filename) const;
    void loadFromFile(const char* filename);
};
