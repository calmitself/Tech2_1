#pragma once
#include "Publication.h"

// Класс Романист: ФИО, годы жизни, произведения, краткая биография
class Novelist : public Publication {
private:
    char* lifeYears;
    char* biography;

public:
    Novelist();
    Novelist(const char* name, const char* years, const char* bio, char** w, int count);
    Novelist(const Novelist& other);
    ~Novelist() override;

    Novelist& operator=(const Novelist& other);

    const char* getLifeYears() const;
    void setLifeYears(const char* years);

    const char* getBiography() const;
    void setBiography(const char* bio);

    void inputFromConsole() override;
    void editFromConsole() override;
    void print(std::ostream& out) const override;
    void saveToFile(std::ofstream& out) const override;
    void loadFromFile(std::ifstream& in) override;
    int getType() const override { return 2; }
};
