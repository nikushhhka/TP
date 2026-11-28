#include "NOTE.h"
#include "Notebook.h"
#include "TextProcessor.h"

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

std::size_t readIndex(const Notebook& book, bool insertion = false) {
    const std::size_t maximum = book.getSize() + (insertion ? 1 : 0);
    if (maximum == 0) {
        throw std::out_of_range("Записная книжка пуста.");
    }
    std::cout << "Допустимый номер: от 1 до " << maximum << '\n';
    const long long number = readNumber("Номер: ");
    if (number <= 0 || static_cast<unsigned long long>(number) > maximum) {
        throw std::out_of_range("Недопустимый номер записи.");
    }
    return static_cast<std::size_t>(number - 1);
}
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    Notebook book;
    for (;;) {
        try {
            std::cout << "\n1. Добавить запись на выбранную позицию\n"
                         "2. Показать записи по позициям\n"
                         "3. Показать одну запись\n"
                         "4. Изменить запись\n"
                         "5. Удалить запись\n"
                         "6. Упорядочить по алфавиту и показать\n"
                         "7. Найти дни рождения по месяцу\n"
                         "8. Обработать английский текст из файла\n"
                         "0. Выход\n";
            switch (readNumber("Ваш выбор: ")) {
                case 1: {
                    const auto index = readIndex(book, true);
                    book.insert(index, readNote());
                    std::cout << "Запись добавлена.\n";
                    break;
                }
                case 2:
                    std::cout << book;
                    break;
                case 3:
                    std::cout << book.at(readIndex(book));
                    break;
                case 4: {
                    const auto index = readIndex(book);
                    book.replace(index, readNote());
                    std::cout << "Запись изменена.\n";
                    break;
                }
                case 5:
                    book.remove(readIndex(book));
                    std::cout << "Запись удалена.\n";
                    break;
                case 6:
                    book.sortAlphabetically();
                    std::cout << book;
                    break;
                case 7: {
                    const long long month = readNumber("Месяц рождения (1–12): ");
                    if (month < 1 || month > 12) {
                        throw std::invalid_argument("Месяц должен быть от 1 до 12.");
                    }
                    book.sortAlphabetically();
                    book.printBirthdays(static_cast<int>(month), std::cout);
                    break;
                }
                case 8: {
                    const std::string path = readLine("Путь к файлу (без кавычек): ");
                    if (path.empty()) {
                        throw std::invalid_argument("Путь не может быть пустым.");
                    }
                    std::cout << "Преобразованный текст:\n";
                    processTextFile(std::filesystem::u8path(path), std::cout);
                    std::cout << '\n';
                    break;
                }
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
