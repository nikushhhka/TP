#include "NOTE.h"

#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
// Получаем символы UTF-8 для сравнения русских и английских имён.
std::u32string alphabetKey(const std::string& text) {
    std::u32string result;
    for (std::size_t position = 0; position < text.size();) {
        const auto first = static_cast<unsigned char>(text[position++]);
        std::uint32_t code;
        int remaining;
        std::uint32_t minimum;
        if (first < 0x80) {
            code = first;
            remaining = 0;
            minimum = 0;
        } else if (first >= 0xC2 && first <= 0xDF) {
            code = first & 0x1F;
            remaining = 1;
            minimum = 0x80;
        } else if (first >= 0xE0 && first <= 0xEF) {
            code = first & 0x0F;
            remaining = 2;
            minimum = 0x800;
        } else if (first >= 0xF0 && first <= 0xF4) {
            code = first & 0x07;
            remaining = 3;
            minimum = 0x10000;
        } else {
            throw std::invalid_argument("Текст должен иметь кодировку UTF-8.");
        }
        for (int i = 0; i < remaining; ++i) {
            if (position == text.size()) {
                throw std::invalid_argument("Неполный символ UTF-8.");
            }
            const auto next = static_cast<unsigned char>(text[position++]);
            if ((next & 0xC0) != 0x80) {
                throw std::invalid_argument("Неверный символ UTF-8.");
            }
            code = (code << 6) | (next & 0x3F);
        }
        if (code < minimum || code > 0x10FFFF ||
            (code >= 0xD800 && code <= 0xDFFF)) {
            throw std::invalid_argument("Неверный символ UTF-8.");
        }
        if (code >= U'A' && code <= U'Z') {
            code += U'a' - U'A';
        }
        if (code >= U'А' && code <= U'Я') {
            code += U'а' - U'А';
        }
        if (code == U'Ё' || code == U'ё') {
            code = U'е' + 1;
        } else if (code >= U'ж' && code <= U'я') {
            ++code;
        }
        result.push_back(static_cast<char32_t>(code));
    }
    return result;
}
}

NOTE::NOTE() {
    log("конструктор по умолчанию");
}

NOTE::NOTE(std::string surname, std::string name, std::string phone,
           int day, int month, int year)
    : surname_(std::move(surname)), name_(std::move(name)),
      phone_(std::move(phone)) {
    checkText(surname_, "Фамилия");
    checkText(name_, "Имя");
    checkText(phone_, "Телефон");
    setBirthday(day, month, year);
    log("конструктор с параметрами");
}

NOTE::NOTE(const NOTE& other)
    : surname_(other.surname_), name_(other.name_), phone_(other.phone_),
      birthday_{other.birthday_[0], other.birthday_[1], other.birthday_[2]} {
    log("конструктор копирования");
}

NOTE::~NOTE() {
    log("деструктор");
}

void NOTE::log(const char* operation) const {
    std::cout << "[NOTE, ";
    if (surname_.empty()) {
        std::cout << "пустая запись";
    } else {
        std::cout << surname_ << ' ' << name_;
    }
    std::cout << "] " << operation << '\n';
}

void NOTE::checkText(const std::string& value, const char* field) {
    if (value.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw std::invalid_argument(std::string(field) + ": поле не может быть пустым.");
    }
    if (value.find_first_of("\t\r\n") != std::string::npos) {
        throw std::invalid_argument(std::string(field) + ": введите одну строку.");
    }
    alphabetKey(value);
}

const std::string& NOTE::getSurname() const {
    return surname_;
}

const std::string& NOTE::getName() const {
    return name_;
}

const std::string& NOTE::getPhone() const {
    return phone_;
}

int NOTE::getDay() const {
    return birthday_[0];
}

int NOTE::getMonth() const {
    return birthday_[1];
}

int NOTE::getYear() const {
    return birthday_[2];
}

void NOTE::setSurname(std::string surname) {
    checkText(surname, "Фамилия");
    surname_ = std::move(surname);
}

void NOTE::setName(std::string name) {
    checkText(name, "Имя");
    name_ = std::move(name);
}

void NOTE::setPhone(std::string phone) {
    checkText(phone, "Телефон");
    phone_ = std::move(phone);
}

void NOTE::setBirthday(int day, int month, int year) {
    if (year < 1 || year > 9999 || month < 1 || month > 12) {
        throw std::invalid_argument("Год должен быть от 1 до 9999, месяц — от 1 до 12.");
    }
    const int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maximum = daysInMonth[month - 1];
    const bool leap = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
    if (month == 2 && leap) {
        maximum = 29;
    }
    if (day < 1 || day > maximum) {
        throw std::invalid_argument("Такого дня в указанном месяце и году нет.");
    }
    birthday_[0] = day;
    birthday_[1] = month;
    birthday_[2] = year;
}

bool NOTE::operator<(const NOTE& other) const {
    const auto left = alphabetKey(surname_);
    const auto right = alphabetKey(other.surname_);
    if (left != right) {
        return left < right;
    }
    return alphabetKey(name_) < alphabetKey(other.name_);
}

void NOTE::swap(NOTE& other) noexcept {
    surname_.swap(other.surname_);
    name_.swap(other.name_);
    phone_.swap(other.phone_);
    for (int i = 0; i < 3; ++i) {
        std::swap(birthday_[i], other.birthday_[i]);
    }
}

NOTE& NOTE::operator=(const NOTE& other) {
    if (this != &other) {
        NOTE copy(other);
        swap(copy);
    }
    return *this;
}

std::istream& operator>>(std::istream& in, NOTE& note) {
    std::string surname, name, phone, date;
    if (!std::getline(in, surname) || !std::getline(in, name) ||
        !std::getline(in, phone) || !std::getline(in, date)) {
        return in;
    }
    std::istringstream input(date);
    int day, month, year;
    char extra;
    if (!(input >> day >> month >> year) || (input >> extra)) {
        throw std::invalid_argument("Дата вводится тремя целыми числами: день месяц год.");
    }
    NOTE replacement(surname, name, phone, day, month, year);
    note.swap(replacement);
    return in;
}

std::ostream& operator<<(std::ostream& out, const NOTE& note) {
    out << "Фамилия: " << note.getSurname()
        << "\nИмя: " << note.getName()
        << "\nТелефон: " << note.getPhone()
        << "\nДата рождения: ";
    const auto oldFill = out.fill('0');
    out << std::setw(2) << note.getDay() << '.'
        << std::setw(2) << note.getMonth() << '.'
        << std::setw(4) << note.getYear() << '\n';
    out.fill(oldFill);
    return out;
}
