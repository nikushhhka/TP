#include "NOTE.h"

#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
std::string readLine(const char* prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Ввод завершён.");
    }
    return line;
}

long long readNumber(const char* prompt) {
    std::istringstream input(readLine(prompt));
    long long value;
    char extra;
    if (!(input >> value) || (input >> extra)) {
        throw std::invalid_argument("Введите одно целое число.");
    }
    return value;
}

std::unique_ptr<NOTE> readNote() {
    std::cout << "Введите четыре строки:\n"
                 "фамилия\nимя\nтелефон\nдата рождения (день месяц год)\n";
    auto note = std::make_unique<NOTE>();
    if (!(std::cin >> *note)) {
        throw std::runtime_error("Не удалось полностью прочитать запись.");
    }
    return note;
}
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::unique_ptr<NOTE> note;
    for (;;) {
        try {
            std::cout << "\n1. Ввести запись\n2. Показать запись\n0. Выход\n";
            switch (readNumber("Ваш выбор: ")) {
                case 1:
                    note = readNote();
                    std::cout << "Запись введена.\n";
                    break;
                case 2:
                    if (!note) {
                        throw std::out_of_range("Запись пока не введена.");
                    }
                    std::cout << *note;
                    break;
                case 0:
                    return 0;
                default:
                    throw std::invalid_argument("Такого пункта меню нет.");
            }
        } catch (const std::exception& error) {
            std::cout << "Ошибка: " << error.what() << '\n';
            if (!std::cin) {
                return 0;
            }
        }
    }
}
