#include "Poet.h"
#include <cstring>

Poet::Poet() : Publication(), lifeYears(nullptr) {
    lifeYears = copyStr("Не указаны");
    std::cout << "[Лог] Вызван конструктор по умолчанию класса Poet\n";
}

Poet::Poet(const char* name, const char* years, char** w, int count)
    : Publication(name, w, count), lifeYears(nullptr) {
    setLifeYears(years);
    std::cout << "[Лог] Вызван конструктор с параметрами класса Poet\n";
}

Poet::Poet(const Poet& other) : Publication(other), lifeYears(nullptr) {
    lifeYears = copyStr(other.lifeYears);
    std::cout << "[Лог] Вызван конструктор копирования класса Poet\n";
}

Poet::~Poet() {
    std::cout << "[Лог] Вызван деструктор класса Poet\n";
    delete[] lifeYears;
}

Poet& Poet::operator=(const Poet& other) {
    if (this != &other) {
        setFullName(other.fullName);
        setWorks(other.works, other.worksCount);
        setLifeYears(other.lifeYears);
    }
    return *this;
}

const char* Poet::getLifeYears() const {
    return lifeYears;
}

void Poet::setLifeYears(const char* years) {
    if (!years || strlen(years) == 0) {
        throw AppException("Годы жизни поэта не могут быть пустыми");
    }
    delete[] lifeYears;
    lifeYears = copyStr(years);
}

void Poet::inputFromConsole() {
    char buffer[512];
    std::cout << "Введите ФИО поэта: ";
    std::cin.getline(buffer, 512);
    setFullName(buffer);

    std::cout << "Введите годы жизни (например, 1799-1837): ";
    std::cin.getline(buffer, 512);
    setLifeYears(buffer);

    int count = 0;
    std::cout << "Сколько основных произведений добавить? ";
    if (!(std::cin >> count) || count < 0) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        throw AppException("Некорректное число произведений");
    }
    std::cin.ignore(10000, '\n');

    clearWorks();
    for (int i = 0; i < count; ++i) {
        std::cout << "Введите название произведения " << (i + 1) << ": ";
        std::cin.getline(buffer, 512);
        addWork(buffer);
    }
}

void Poet::editFromConsole() {
    int choice = 0;
    char buffer[512];
    std::cout << "Что изменить у поэта?\n"
              << "1. ФИО\n"
              << "2. Годы жизни\n"
              << "3. Добавить произведение\n"
              << "4. Перезаписать весь список произведений\n"
              << "Выбор: ";
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        throw AppException("Ошибка ввода пункта редактирования");
    }
    std::cin.ignore(10000, '\n');

    if (choice == 1) {
        std::cout << "Новое ФИО: ";
        std::cin.getline(buffer, 512);
        setFullName(buffer);
    } else if (choice == 2) {
        std::cout << "Новые годы жизни: ";
        std::cin.getline(buffer, 512);
        setLifeYears(buffer);
    } else if (choice == 3) {
        std::cout << "Название нового произведения: ";
        std::cin.getline(buffer, 512);
        addWork(buffer);
    } else if (choice == 4) {
        int count = 0;
        std::cout << "Сколько произведений ввести? ";
        if (!(std::cin >> count) || count < 0) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            throw AppException("Некорректное число");
        }
        std::cin.ignore(10000, '\n');
        clearWorks();
        for (int i = 0; i < count; ++i) {
            std::cout << "Произведение " << (i + 1) << ": ";
            std::cin.getline(buffer, 512);
            addWork(buffer);
        }
    } else {
        throw AppException("Неизвестный пункт меню");
    }
}

void Poet::print(std::ostream& out) const {
    out << "[Поэт] ФИО: " << fullName << " | Годы жизни: " << lifeYears << "\n";
    out << "   Основные произведения (" << worksCount << "): ";
    if (worksCount == 0) {
        out << "нет";
    } else {
        for (int i = 0; i < worksCount; ++i) {
            out << "\"" << works[i] << "\"" << (i < worksCount - 1 ? ", " : "");
        }
    }
    out << "\n";
}

void Poet::saveToFile(std::ofstream& out) const {
    out << getType() << "\n";
    out << fullName << "\n";
    out << lifeYears << "\n";
    out << worksCount << "\n";
    for (int i = 0; i < worksCount; ++i) {
        out << works[i] << "\n";
    }
}

void Poet::loadFromFile(std::ifstream& in) {
    char buffer[512];
    if (!in.getline(buffer, 512)) throw AppException("Ошибка чтения ФИО поэта из файла");
    setFullName(buffer);

    if (!in.getline(buffer, 512)) throw AppException("Ошибка чтения годов жизни из файла");
    setLifeYears(buffer);

    int count = 0;
    if (!(in >> count) || count < 0) throw AppException("Ошибка чтения количества произведений поэта");
    in.ignore(10000, '\n');

    clearWorks();
    for (int i = 0; i < count; ++i) {
        if (!in.getline(buffer, 512)) throw AppException("Ошибка чтения произведения поэта из файла");
        addWork(buffer);
    }
}
