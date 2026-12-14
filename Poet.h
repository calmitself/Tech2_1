#pragma once
#include "Publication.h"

// Класс Поэт: ФИО, годы жизни, основные произведения
class Poet : public Publication {
private:
    char* lifeYears; // Годы жизни, например 1799-1837

public:
    Poet();
    Poet(const char* name, const char* years, char** w, int count);
    Poet(const Poet& other);
    ~Poet() override;

    Poet& operator=(const Poet& other);

    const char* getLifeYears() const;
    void setLifeYears(const char* years);

    void inputFromConsole() override;
    void editFromConsole() override;
    void print(std::ostream& out) const override;
    void saveToFile(std::ofstream& out) const override;
    void loadFromFile(std::ifstream& in) override;
    int getType() const override { return 1; }
};
