#pragma once
#include "Publication.h"

// Класс Фантаст: ФИО, произведения, сняты ли фильмы по книгам
class SciFiWriter : public Publication {
private:
    bool hasMovies; // true если есть экранизации, false если нет

public:
    SciFiWriter();
    SciFiWriter(const char* name, bool movies, char** w, int count);
    SciFiWriter(const SciFiWriter& other);
    ~SciFiWriter() override;

    SciFiWriter& operator=(const SciFiWriter& other);

    bool getHasMovies() const;
    void setHasMovies(bool movies);

    void inputFromConsole() override;
    void editFromConsole() override;
    void print(std::ostream& out) const override;
    void saveToFile(std::ofstream& out) const override;
    void loadFromFile(std::ifstream& in) override;
    int getType() const override { return 3; }
};
