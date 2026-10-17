#pragma once

#include "Figure.h"

#include <cstddef>
#include <filesystem>

class Keeper {
public:
    Keeper();
    explicit Keeper(std::size_t initialCapacity);
    Keeper(const Keeper& other);
    ~Keeper();

    Keeper& operator=(const Keeper& other);
    friend std::ostream& operator<<(std::ostream& out, const Keeper& keeper);

    std::size_t getSize() const;
    void add(std::unique_ptr<Figure> figure);
    const Figure& at(std::size_t index) const;
    void replace(std::size_t index, std::unique_ptr<Figure> figure);
    void remove(std::size_t index);
    void save(const std::filesystem::path& path) const;
    void load(const std::filesystem::path& path);

private:
    using Item = std::unique_ptr<Figure>;

    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
    std::unique_ptr<Item[]> items_;

    void checkIndex(std::size_t index) const;
    void reserve(std::size_t capacity);
    void swap(Keeper& other) noexcept;
};
