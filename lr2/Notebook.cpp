#include "Notebook.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

Notebook::Notebook() {
    std::cout << "[Notebook] конструктор по умолчанию\n";
}

Notebook::Notebook(std::size_t capacity) {
    reserve(capacity);
    std::cout << "[Notebook] конструктор с параметрами\n";
}

Notebook::Notebook(const Notebook& other) {
    reserve(other.size_);
    for (std::size_t i = 0; i < other.size_; ++i) {
        items_[i] = std::make_unique<NOTE>(*other.items_[i]);
        ++size_;
    }
    std::cout << "[Notebook] конструктор копирования\n";
}

Notebook::~Notebook() {
    std::cout << "[Notebook] деструктор\n";
}

void Notebook::swap(Notebook& other) noexcept {
    items_.swap(other.items_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

Notebook& Notebook::operator=(const Notebook& other) {
    if (this != &other) {
        Notebook copy(other);
        swap(copy);
    }
    return *this;
}

std::size_t Notebook::getSize() const {
    return size_;
}

void Notebook::checkIndex(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Записи с таким номером нет.");
    }
}

const NOTE& Notebook::at(std::size_t index) const {
    checkIndex(index);
    return *items_[index];
}

void Notebook::reserve(std::size_t capacity) {
    if (capacity <= capacity_) {
        return;
    }
    auto replacement = std::make_unique<Item[]>(capacity);
    for (std::size_t i = 0; i < size_; ++i) {
        replacement[i] = std::move(items_[i]);
    }
    items_ = std::move(replacement);
    capacity_ = capacity;
}

void Notebook::insert(std::size_t index, std::unique_ptr<NOTE> note) {
    if (index > size_) {
        throw std::out_of_range("Позиция добавления выходит за границы коллекции.");
    }
    if (!note) {
        throw std::invalid_argument("Нельзя добавить пустой указатель.");
    }
    if (size_ == capacity_) {
        if (capacity_ > std::numeric_limits<std::size_t>::max() / 2) {
            throw std::length_error("Слишком много записей.");
        }
        reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    for (std::size_t i = size_; i > index; --i) {
        items_[i] = std::move(items_[i - 1]);
    }
    items_[index] = std::move(note);
    ++size_;
}

void Notebook::replace(std::size_t index, std::unique_ptr<NOTE> note) {
    checkIndex(index);
    if (!note) {
        throw std::invalid_argument("Нельзя заменить запись пустым указателем.");
    }
    items_[index] = std::move(note);
}

void Notebook::remove(std::size_t index) {
    checkIndex(index);
    for (std::size_t i = index; i + 1 < size_; ++i) {
        items_[i] = std::move(items_[i + 1]);
    }
    --size_;
    items_[size_].reset();
}

void Notebook::sortAlphabetically() {
    // Сортировка вставками: равные записи сохраняют взаимный порядок.
    for (std::size_t i = 1; i < size_; ++i) {
        std::size_t position = i;
        while (position > 0 && *items_[position] < *items_[position - 1]) {
            items_[position].swap(items_[position - 1]);
            --position;
        }
    }
}

void Notebook::printBirthdays(int month, std::ostream& out) const {
    if (month < 1 || month > 12) {
        throw std::invalid_argument("Месяц должен быть от 1 до 12.");
    }
    bool found = false;
    for (std::size_t i = 0; i < size_; ++i) {
        if (items_[i]->getMonth() == month) {
            out << "\nЗапись " << i + 1 << '\n' << *items_[i];
            found = true;
        }
    }
    if (!found) {
        out << "Людей с днём рождения в этом месяце нет.\n";
    }
}

std::ostream& operator<<(std::ostream& out, const Notebook& book) {
    if (book.getSize() == 0) {
        return out << "Записная книжка пуста.\n";
    }
    for (std::size_t i = 0; i < book.getSize(); ++i) {
        out << "\nЗапись " << i + 1 << '\n' << *book.items_[i];
    }
    return out;
}
