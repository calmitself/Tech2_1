#include "Publication.h"
#include <cstring>

char* Publication::copyStr(const char* src) const {
    if (!src) {
        char* empty = new char[1];
        empty[0] = '\0';
        return empty;
    }
    char* dest = new char[strlen(src) + 1];
    strcpy(dest, src);
    return dest;
}

void Publication::clearWorks() {
    if (works) {
        for (int i = 0; i < worksCount; ++i) {
            delete[] works[i];
        }
        delete[] works;
        works = nullptr;
    }
    worksCount = 0;
}

Publication::Publication() : fullName(nullptr), works(nullptr), worksCount(0) {
    fullName = copyStr("Неизвестно");
    std::cout << "[Лог] Вызван конструктор по умолчанию класса Publication\n";
}

Publication::Publication(const char* name, char** w, int count) : fullName(nullptr), works(nullptr), worksCount(0) {
    setFullName(name);
    setWorks(w, count);
    std::cout << "[Лог] Вызван конструктор с параметрами класса Publication\n";
}

Publication::Publication(const Publication& other) : fullName(nullptr), works(nullptr), worksCount(0) {
    fullName = copyStr(other.fullName);
    setWorks(other.works, other.worksCount);
    std::cout << "[Лог] Вызван конструктор копирования класса Publication\n";
}

Publication::~Publication() {
    std::cout << "[Лог] Вызван деструктор класса Publication (" << (fullName ? fullName : "") << ")\n";
    delete[] fullName;
    clearWorks();
}

const char* Publication::getFullName() const {
    return fullName;
}

void Publication::setFullName(const char* name) {
    if (!name || strlen(name) == 0) {
        throw AppException("ФИО автора не может быть пустым");
    }
    delete[] fullName;
    fullName = copyStr(name);
}

int Publication::getWorksCount() const {
    return worksCount;
}

const char* Publication::getWork(int index) const {
    if (index < 0 || index >= worksCount) {
        throw AppException("Выход за границы списка произведений");
    }
    return works[index];
}

void Publication::setWorks(char** w, int count) {
    if (count < 0) {
        throw AppException("Количество произведений не может быть отрицательным");
    }
    clearWorks();
    if (count > 0 && w != nullptr) {
        worksCount = count;
        works = new char*[worksCount];
        for (int i = 0; i < worksCount; ++i) {
            works[i] = copyStr(w[i]);
        }
    }
}

void Publication::addWork(const char* work) {
    if (!work || strlen(work) == 0) {
        throw AppException("Название произведения не может быть пустым");
    }
    char** newWorks = new char*[worksCount + 1];
    for (int i = 0; i < worksCount; ++i) {
        newWorks[i] = works[i];
    }
    newWorks[worksCount] = copyStr(work);
    delete[] works;
    works = newWorks;
    worksCount++;
}

std::ostream& operator<<(std::ostream& out, const Publication& pub) {
    pub.print(out);
    return out;
}
