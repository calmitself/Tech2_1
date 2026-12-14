#include "Novelist.h"
#include <cstring>

Novelist::Novelist() : Publication(), lifeYears(nullptr), biography(nullptr) {
    lifeYears = copyStr("Не указаны");
    biography = copyStr("Нет биографии");
    std::cout << "[Лог] Вызван конструктор по умолчанию класса Novelist\n";
}

Novelist::Novelist(const char* name, const char* years, const char* bio, char** w, int count)
    : Publication(name, w, count), lifeYears(nullptr), biography(nullptr) {
    setLifeYears(years);
    setBiography(bio);
    std::cout << "[Лог] Вызван конструктор с параметрами класса Novelist\n";
}

Novelist::Novelist(const Novelist& other) : Publication(other), lifeYears(nullptr), biography(nullptr) {
    lifeYears = copyStr(other.lifeYears);
    biography = copyStr(other.biography);
    std::cout << "[Лог] Вызван конструктор копирования класса Novelist\n";
}

Novelist::~Novelist() {
    std::cout << "[Лог] Вызван деструктор класса Novelist\n";
    delete[] lifeYears;
    delete[] biography;
}

Novelist& Novelist::operator=(const Novelist& other) {
    if (this != &other) {
        setFullName(other.fullName);
        setWorks(other.works, other.worksCount);
        setLifeYears(other.lifeYears);
        setBiography(other.biography);
    }
    return *this;
}

const char* Novelist::getLifeYears() const {
    return lifeYears;
}

void Novelist::setLifeYears(const char* years) {
    if (!years || strlen(years) == 0) {
        throw AppException("Годы жизни романиста не могут быть пустыми");
    }
    delete[] lifeYears;
    lifeYears = copyStr(years);
}

const char* Novelist::getBiography() const {
    return biography;
}

void Novelist::setBiography(const char* bio) {
    if (!bio || strlen(bio) == 0) {
        throw AppException("Биография романиста не может быть пустой");
    }
    delete[] biography;
    biography = copyStr(bio);
}

void Novelist::inputFromConsole() {
    char buffer[1024];
    std::cout << "Введите ФИО романиста: ";
    std::cin.getline(buffer, 1024);
    setFullName(buffer);

    std::cout << "Введите годы жизни: ";
    std::cin.getline(buffer, 1024);
    setLifeYears(buffer);

    std::cout << "Введите краткую биографию: ";
    std::cin.getline(buffer, 1024);
    setBiography(buffer);

    int count = 0;
    std::cout << "Сколько произведений добавить? ";
    if (!(std::cin >> count) || count < 0) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        throw AppException("Некорректное число произведений");
    }
    std::cin.ignore(10000, '\n');

    clearWorks();
    for (int i = 0; i < count; ++i) {
        std::cout << "Введите название произведения " << (i + 1) << ": ";
        std::cin.getline(buffer, 1024);
        addWork(buffer);
    }
}

void Novelist::editFromConsole() {
    int choice = 0;
    char buffer[1024];
    std::cout << "Что изменить у романиста?\n"
              << "1. ФИО\n"
              << "2. Годы жизни\n"
              << "3. Краткую биографию\n"
              << "4. Добавить произведение\n"
              << "5. Перезаписать весь список произведений\n"
              << "Выбор: ";
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        throw AppException("Ошибка ввода пункта редактирования");
    }
    std::cin.ignore(10000, '\n');

    if (choice == 1) {
        std::cout << "Новое ФИО: ";
        std::cin.getline(buffer, 1024);
        setFullName(buffer);
    } else if (choice == 2) {
        std::cout << "Новые годы жизни: ";
        std::cin.getline(buffer, 1024);
        setLifeYears(buffer);
    } else if (choice == 3) {
        std::cout << "Новая биография: ";
        std::cin.getline(buffer, 1024);
        setBiography(buffer);
    } else if (choice == 4) {
        std::cout << "Название нового произведения: ";
        std::cin.getline(buffer, 1024);
        addWork(buffer);
    } else if (choice == 5) {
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
            std::cin.getline(buffer, 1024);
            addWork(buffer);
        }
    } else {
        throw AppException("Неизвестный пункт меню");
    }
}

void Novelist::print(std::ostream& out) const {
    out << "[Романист] ФИО: " << fullName << " | Годы жизни: " << lifeYears << "\n";
    out << "   Краткая биография: " << biography << "\n";
    out << "   Произведения (" << worksCount << "): ";
    if (worksCount == 0) {
        out << "нет";
    } else {
        for (int i = 0; i < worksCount; ++i) {
            out << "\"" << works[i] << "\"" << (i < worksCount - 1 ? ", " : "");
        }
    }
    out << "\n";
}

void Novelist::saveToFile(std::ofstream& out) const {
    out << getType() << "\n";
    out << fullName << "\n";
    out << lifeYears << "\n";
    out << biography << "\n";
    out << worksCount << "\n";
    for (int i = 0; i < worksCount; ++i) {
        out << works[i] << "\n";
    }
}

void Novelist::loadFromFile(std::ifstream& in) {
    char buffer[1024];
    if (!in.getline(buffer, 1024)) throw AppException("Ошибка чтения ФИО романиста из файла");
    setFullName(buffer);

    if (!in.getline(buffer, 1024)) throw AppException("Ошибка чтения годов жизни из файла");
    setLifeYears(buffer);

    if (!in.getline(buffer, 1024)) throw AppException("Ошибка чтения биографии из файла");
    setBiography(buffer);

    int count = 0;
    if (!(in >> count) || count < 0) throw AppException("Ошибка чтения количества произведений романиста");
    in.ignore(10000, '\n');

    clearWorks();
    for (int i = 0; i < count; ++i) {
        if (!in.getline(buffer, 1024)) throw AppException("Ошибка чтения произведения романиста");
        addWork(buffer);
    }
}
