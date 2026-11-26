#pragma once

#include "NOTE.h"

#include <cstddef>
#include <iosfwd>
#include <memory>

class Notebook {
public:
    Notebook();
    explicit Notebook(std::size_t capacity);
    Notebook(const Notebook& other);
    ~Notebook();

    Notebook& operator=(const Notebook& other);
    std::size_t getSize() const;
    const NOTE& at(std::size_t index) const;
    void insert(std::size_t index, std::unique_ptr<NOTE> note);
    void replace(std::size_t index, std::unique_ptr<NOTE> note);
    void remove(std::size_t index);
    void sortAlphabetically();
    void printBirthdays(int month, std::ostream& out) const;

    friend std::ostream& operator<<(std::ostream& out, const Notebook& book);

private:
    using Item = std::unique_ptr<NOTE>;
    std::unique_ptr<Item[]> items_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void checkIndex(std::size_t index) const;
    void reserve(std::size_t capacity);
    void swap(Notebook& other) noexcept;
};
