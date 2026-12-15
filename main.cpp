#include <iostream>
#include <locale>
#include <windows.h>
#include "Keeper.h"

void showMenu() {
    std::cout << "\nМеню управления базой печатного издания:\n"
              << "1. Добавить Поэта\n"
              << "2. Добавить Романиста\n"
              << "3. Добавить Фантаста\n"
              << "4. Вывести все записи на экран\n"
              << "5. Изменить данные выбранной записи\n"
              << "6. Удалить запись по номеру\n"
              << "7. Сохранить базу в файл\n"
              << "8. Загрузить базу из файла\n"
     //         << "9. Проверить конструктор копирования Keeper\n"
              << "0. Выход\n"
              << "Выберите действие: ";
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Keeper keeper;
    int choice = -1;
    char filename[256];

    while (choice != 0) {
        showMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка: введите число от 0 до 9.\n";
            continue;
        }
        std::cin.ignore(10000, '\n');

        try {
            if (choice == 1) {
                Publication* p = new Poet();
                try {
                    p->inputFromConsole();
                    keeper += p;
                    std::cout << "Поэт успешно добавлен.\n";
                } catch (...) {
                    delete p;
                    throw;
                }
            } else if (choice == 2) {
                Publication* n = new Novelist();
                try {
                    n->inputFromConsole();
                    keeper += n;
                    std::cout << "Романист успешно добавлен.\n";
                } catch (...) {
                    delete n;
                    throw;
                }
            } else if (choice == 3) {
                Publication* s = new SciFiWriter();
                try {
                    s->inputFromConsole();
                    keeper += s;
                    std::cout << "Фантаст успешно добавлен.\n";
                } catch (...) {
                    delete s;
                    throw;
                }
            } else if (choice == 4) {
                keeper.printAll();
            } else if (choice == 5) {
                keeper.printAll();
                if (keeper.getSize() > 0) {
                    int idx = 0;
                    std::cout << "Введите номер записи для редактирования: ";
                    if (!(std::cin >> idx)) {
                        std::cin.clear();
                        std::cin.ignore(10000, '\n');
                        throw AppException("Некорректный ввод номера");
                    }
                    std::cin.ignore(10000, '\n');
                    keeper.editItem(idx - 1);
                    std::cout << "Данные обновлены.\n";
                }
            } else if (choice == 6) {
                keeper.printAll();
                if (keeper.getSize() > 0) {
                    int idx = 0;
                    std::cout << "Введите номер записи для удаления: ";
                    if (!(std::cin >> idx)) {
                        std::cin.clear();
                        std::cin.ignore(10000, '\n');
                        throw AppException("Некорректный ввод номера");
                    }
                    std::cin.ignore(10000, '\n');
                    keeper -= (idx - 1);
                    std::cout << "Запись удалена.\n";
                }
            } else if (choice == 7) {
                std::cout << "Введите имя файла для сохранения (например, base.txt): ";
                std::cin.getline(filename, 256);
                keeper.saveToFile(filename);
            } else if (choice == 8) {
                std::cout << "Введите имя файла для загрузки (например, base.txt): ";
                std::cin.getline(filename, 256);
                keeper.loadFromFile(filename);
            } else if (choice == 9) {
                std::cout << "Создаем копию текущего контейнера Keeper...\n";
                Keeper copyKeeper(keeper);
                std::cout << "Содержимое копии:\n";
                copyKeeper.printAll();
                std::cout << "Выходим из блока, сейчас сработают деструкторы копии:\n";
            } else if (choice == 0) {
                std::cout << "Завершение работы программы...\n";
            } else {
                std::cout << "Неизвестный пункт меню.\n";
            }
        } catch (const AppException& e) {
            std::cout << "[Исключение] " << e.what() << "\n";
        }
    }

    return 0;
}
