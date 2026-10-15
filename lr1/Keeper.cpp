#include "Keeper.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

Keeper::Keeper() {
    std::cout << "[Keeper] конструктор по умолчанию\n";
}

Keeper::Keeper(std::size_t initialCapacity) {
    reserve(initialCapacity);
    std::cout << "[Keeper] конструктор с параметрами\n";
}

Keeper::Keeper(const Keeper& other) {
    reserve(other.size_);
    for (std::size_t i = 0; i < other.size_; ++i) {
        add(other.items_[i]->clone());
    }
    std::cout << "[Keeper] конструктор копирования\n";
}

Keeper::~Keeper() {
    std::cout << "[Keeper] деструктор\n";
}

Keeper& Keeper::operator=(const Keeper& other) {
    if (this != &other) {
        Keeper copy(other);
        swap(copy);
    }
    return *this;
}

std::size_t Keeper::getSize() const {
    return size_;
}

void Keeper::add(std::unique_ptr<Figure> figure) {
    if (!figure) {
        throw std::invalid_argument("Нельзя добавить пустой объект.");
    }
    if (size_ == capacity_) {
        if (capacity_ > std::numeric_limits<std::size_t>::max() / 2) {
            throw std::length_error("Слишком много фигур.");
        }
        reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    items_[size_] = std::move(figure);
    ++size_;
}

const Figure& Keeper::at(std::size_t index) const {
    checkIndex(index);
    return *items_[index];
}

void Keeper::replace(std::size_t index, std::unique_ptr<Figure> figure) {
    checkIndex(index);
    if (!figure) {
        throw std::invalid_argument("Нельзя заменить фигуру пустым объектом.");
    }
    items_[index] = std::move(figure);
}

void Keeper::remove(std::size_t index) {
    checkIndex(index);
    while (index + 1 < size_) {
        items_[index] = std::move(items_[index + 1]);
        ++index;
    }
    --size_;
    items_[size_].reset();
}

void Keeper::checkIndex(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Фигуры с таким номером нет.");
    }
}

void Keeper::reserve(std::size_t capacity) {
    if (capacity <= capacity_) {
        return;
    }
    auto newItems = std::make_unique<Item[]>(capacity);
    for (std::size_t i = 0; i < size_; ++i) {
        newItems[i] = std::move(items_[i]);
    }
    items_ = std::move(newItems);
    capacity_ = capacity;
}

void Keeper::swap(Keeper& other) noexcept {
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
    items_.swap(other.items_);
}

std::ostream& operator<<(std::ostream& out, const Keeper& keeper) {
    if (keeper.getSize() == 0) {
        return out << "Коллекция пуста.\n";
    }
    for (std::size_t i = 0; i < keeper.getSize(); ++i) {
        out << '\n' << i + 1 << ". " << *keeper.items_[i];
    }
    return out;
}
