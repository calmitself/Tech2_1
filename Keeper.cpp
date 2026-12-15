#include "Keeper.h"
#include <fstream>

void Keeper::resize(int newCapacity) {
    Publication** newItems = new Publication*[newCapacity];
    for (int i = 0; i < size; ++i) {
        newItems[i] = items[i];
    }
    delete[] items;
    items = newItems;
    capacity = newCapacity;
}

void Keeper::clear() {
    if (items) {
        for (int i = 0; i < size; ++i) {
            delete items[i];
        }
        delete[] items;
        items = nullptr;
    }
    size = 0;
    capacity = 0;
}

Keeper::Keeper() : items(nullptr), size(0), capacity(4) {
    items = new Publication*[capacity];
    std::cout << "[Лог] Вызван конструктор по умолчанию класса Keeper\n";
}

Keeper::Keeper(int initialCapacity) : items(nullptr), size(0), capacity(initialCapacity) {
    if (initialCapacity <= 0) {
        throw AppException("Начальная вместимость Keeper должна быть больше 0");
    }
    items = new Publication*[capacity];
    std::cout << "[Лог] Вызван конструктор с параметрами класса Keeper\n";
}

Keeper::Keeper(const Keeper& other) : items(nullptr), size(other.size), capacity(other.capacity) {
    items = new Publication*[capacity];
    for (int i = 0; i < size; ++i) {
        int type = other.items[i]->getType();
        if (type == 1) {
            items[i] = new Poet(*dynamic_cast<Poet*>(other.items[i]));
        } else if (type == 2) {
            items[i] = new Novelist(*dynamic_cast<Novelist*>(other.items[i]));
        } else if (type == 3) {
            items[i] = new SciFiWriter(*dynamic_cast<SciFiWriter*>(other.items[i]));
        }
    }
    std::cout << "[Лог] Вызван конструктор копирования класса Keeper\n";
}

Keeper::~Keeper() {
    std::cout << "[Лог] Вызван деструктор класса Keeper\n";
    clear();
}

int Keeper::getSize() const {
    return size;
}

Publication* Keeper::operator[](int index) const {
    if (index < 0 || index >= size) {
        throw AppException("Неверный индекс элемента в Keeper");
    }
    return items[index];
}

Keeper& Keeper::operator+=(Publication* item) {
    if (!item) {
        throw AppException("Попытка добавить пустой указатель в Keeper");
    }
    if (size >= capacity) {
        resize(capacity == 0 ? 4 : capacity * 2);
    }
    items[size++] = item;
    return *this;
}

Keeper& Keeper::operator-=(int index) {
    if (index < 0 || index >= size) {
        throw AppException("Невозможно удалить элемент: индекс вне диапазона");
    }
    delete items[index];
    for (int i = index; i < size - 1; ++i) {
        items[i] = items[i + 1];
    }
    size--;
    return *this;
}

void Keeper::printAll() const {
    if (size == 0) {
        std::cout << "Список изданий пуст.\n";
        return;
    }
    std::cout << "\nТекущий список в базе (" << size << " шт.):\n";
    for (int i = 0; i < size; ++i) {
        std::cout << (i + 1) << ". " << *items[i];
    }
    std::cout << "\n";
}

void Keeper::editItem(int index) {
    if (index < 0 || index >= size) {
        throw AppException("Невозможно изменить элемент: индекс вне диапазона");
    }
    items[index]->editFromConsole();
}

void Keeper::saveToFile(const char* filename) const {
    if (!filename || strlen(filename) == 0) {
        throw AppException("Имя файла не задано");
    }
    std::ofstream out(filename);
    if (!out.is_open()) {
        throw AppException("Не удалось открыть файл для записи");
    }

    out << size << "\n";
    for (int i = 0; i < size; ++i) {
        items[i]->saveToFile(out);
    }
    out.close();
    std::cout << "Данные успешно сохранены в файл: " << filename << "\n";
}

void Keeper::loadFromFile(const char* filename) {
    if (!filename || strlen(filename) == 0) {
        throw AppException("Имя файла не задано");
    }
    std::ifstream in(filename);
    if (!in.is_open()) {
        throw AppException("Не удалось открыть файл для чтения (возможно, он не существует)");
    }

    int newSize = 0;
    if (!(in >> newSize) || newSize < 0) {
        throw AppException("Файл поврежден или имеет неверный формат");
    }
    in.ignore(10000, '\n');

    // Очищаем текущие данные перед полной загрузкой из файла
    clear();
    capacity = newSize > 4 ? newSize : 4;
    items = new Publication*[capacity];

    for (int i = 0; i < newSize; ++i) {
        int type = 0;
        if (!(in >> type)) {
            throw AppException("Не удалось прочитать тип объекта из файла");
        }
        in.ignore(10000, '\n');

        Publication* obj = nullptr;
        try {
            if (type == 1) {
                obj = new Poet();
            } else if (type == 2) {
                obj = new Novelist();
            } else if (type == 3) {
                obj = new SciFiWriter();
            } else {
                throw AppException("Неизвестный тип записи в файле");
            }

            obj->loadFromFile(in);
            *this += obj;
        } catch (...) {
            delete obj;
            throw;
        }
    }
    in.close();
    std::cout << "Данные успешно загружены из файла: " << filename << "\n";
}
