#include "FlatFigure.h"
#include "Keeper.h"
#include "SolidFigure.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
template <typename T>
T readNumber(const char* prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Ввод завершён.");
    }
    for (char& character : line) {
        if (character == ',') {
            character = '.';
        }
    }
    std::istringstream input(line);
    T value{};
    char extra{};
    if (!(input >> value) || (input >> extra)) {
        throw std::invalid_argument("Введите одно число указанного типа.");
    }
    return value;
}

std::unique_ptr<Figure> readFigure() {
    std::cout << "1. Прямоугольник\n"
                 "2. Круг\n"
                 "3. Прямоугольный параллелепипед\n"
                 "4. Шар\n";
    switch (readNumber<int>("Тип фигуры: ")) {
        case 1: {
            const double length = readNumber<double>("Длина: ");
            const double width = readNumber<double>("Ширина: ");
            return std::make_unique<FlatFigure>(FlatFigure::Type::Rectangle, length, width);
        }
        case 2:
            return std::make_unique<FlatFigure>(
                FlatFigure::Type::Circle, readNumber<double>("Радиус: "));
        case 3: {
            const double length = readNumber<double>("Длина: ");
            const double width = readNumber<double>("Ширина: ");
            const double height = readNumber<double>("Высота: ");
            return std::make_unique<SolidFigure>(SolidFigure::Type::Box, length, width, height);
        }
        case 4:
            return std::make_unique<SolidFigure>(
                SolidFigure::Type::Sphere, readNumber<double>("Радиус: "));
        default:
            throw std::invalid_argument("Выберите тип фигуры от 1 до 4.");
    }
}
std::size_t readIndex(const Keeper& keeper) {
    if (keeper.getSize() == 0) {
        throw std::out_of_range("Коллекция пуста.");
    }
    const long long number = readNumber<long long>("Номер фигуры: ");
    if (number <= 0 || static_cast<unsigned long long>(number) > keeper.getSize()) {
        throw std::out_of_range("Фигуры с таким номером нет.");
    }
    return static_cast<std::size_t>(number - 1);
}

}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    Keeper keeper;
    for (;;) {
        std::cout << "\n1. Добавить фигуру\n"
                     "2. Показать все фигуры\n"
                     "3. Показать одну фигуру\n"
                     "4. Изменить фигуру\n"
                     "5. Удалить фигуру\n"
                     "0. Выход\n";
        try {
            switch (readNumber<int>("Ваш выбор: ")) {
                case 1:
                    keeper.add(readFigure());
                    std::cout << "Фигура добавлена.\n";
                    break;
                case 2:
                    std::cout << keeper;
                    break;
                case 3:
                    std::cout << keeper.at(readIndex(keeper));
                    break;
                case 4: {
                    const auto index = readIndex(keeper);
                    keeper.replace(index, readFigure());
                    std::cout << "Фигура изменена.\n";
                    break;
                }
                case 5:
                    keeper.remove(readIndex(keeper));
                    std::cout << "Фигура удалена.\n";
                    break;
                case 0:
                    return 0;
                default:
                    throw std::invalid_argument("Такого пункта меню нет.");
            }
        } catch (const std::exception& error) {
            if (!std::cin) {
                std::cout << '\n' << error.what() << '\n';
                return 0;
            }
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
}
