#include "SciFiWriter.h"
#include <cstring>

SciFiWriter::SciFiWriter() : Publication(), hasMovies(false) {
    std::cout << "[Лог] Вызван конструктор по умолчанию класса SciFiWriter\n";
}

SciFiWriter::SciFiWriter(const char* name, bool movies, char** w, int count)
    : Publication(name, w, count), hasMovies(movies) {
    std::cout << "[Лог] Вызван конструктор с параметрами класса SciFiWriter\n";
}

SciFiWriter::SciFiWriter(const SciFiWriter& other) : Publication(other), hasMovies(other.hasMovies) {
    std::cout << "[Лог] Вызван конструктор копирования класса SciFiWriter\n";
}

SciFiWriter::~SciFiWriter() {
    std::cout << "[Лог] Вызван деструктор класса SciFiWriter\n";
}

SciFiWriter& SciFiWriter::operator=(const SciFiWriter& other) {
    if (this != &other) {
        setFullName(other.fullName);
        setWorks(other.works, other.worksCount);
        hasMovies = other.hasMovies;
    }
    return *this;
}

bool SciFiWriter::getHasMovies() const {
    return hasMovies;
}

void SciFiWriter::setHasMovies(bool movies) {
    hasMovies = movies;
}

void SciFiWriter::inputFromConsole() {
    char buffer[512];
    std::cout << "Введите ФИО писателя-фантаста: ";
    std::cin.getline(buffer, 512);
    setFullName(buffer);

    int movieFlag = 0;
    std::cout << "Сняты ли фильмы по книгам? (1 - Да, 0 - Нет): ";
    if (!(std::cin >> movieFlag) || (movieFlag != 0 && movieFlag != 1)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        throw AppException("Нужно ввести 1 (Да) или 0 (Нет)");
    }
    hasMovies = (movieFlag == 1);
    std::cin.ignore(10000, '\n');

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
        std::cin.getline(buffer, 512);
        addWork(buffer);
    }
}

void SciFiWriter::editFromConsole() {
    int choice = 0;
    char buffer[512];
    std::cout << "Что изменить у фантаста?\n"
              << "1. ФИО\n"
              << "2. Статус экранизаций (сняты ли фильмы)\n"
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
        int movieFlag = 0;
        std::cout << "Сняты ли фильмы по книгам? (1 - Да, 0 - Нет): ";
        if (!(std::cin >> movieFlag) || (movieFlag != 0 && movieFlag != 1)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            throw AppException("Нужно ввести 1 или 0");
        }
        hasMovies = (movieFlag == 1);
        std::cin.ignore(10000, '\n');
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

void SciFiWriter::print(std::ostream& out) const {
    out << "[Фантаст] ФИО: " << fullName << " | Экранизации: " << (hasMovies ? "Да" : "Нет") << "\n";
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

void SciFiWriter::saveToFile(std::ofstream& out) const {
    out << getType() << "\n";
    out << fullName << "\n";
    out << (hasMovies ? 1 : 0) << "\n";
    out << worksCount << "\n";
    for (int i = 0; i < worksCount; ++i) {
        out << works[i] << "\n";
    }
}

void SciFiWriter::loadFromFile(std::ifstream& in) {
    char buffer[512];
    if (!in.getline(buffer, 512)) throw AppException("Ошибка чтения ФИО фантаста из файла");
    setFullName(buffer);

    int movieFlag = 0;
    if (!(in >> movieFlag)) throw AppException("Ошибка чтения статуса фильмов из файла");
    hasMovies = (movieFlag == 1);

    int count = 0;
    if (!(in >> count) || count < 0) throw AppException("Ошибка чтения количества произведений фантаста");
    in.ignore(10000, '\n');

    clearWorks();
    for (int i = 0; i < count; ++i) {
        if (!in.getline(buffer, 512)) throw AppException("Ошибка чтения произведения фантаста");
        addWork(buffer);
    }
}
