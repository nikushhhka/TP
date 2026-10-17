#include "Keeper.h"

#include "FlatFigure.h"
#include "SolidFigure.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>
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

namespace {
constexpr char fileHeader[] = "KEEPER 1";
constexpr char fileEnd[] = "END";

enum class RecordType { Rectangle, Circle, Box, Sphere };

std::unique_ptr<Figure> parseRecord(const std::string& line) {
    std::istringstream input(line);
    input.imbue(std::locale::classic());

    std::string tag;
    input >> tag;
    RecordType type;
    int dimensionCount;
    if (tag == "RECT") {
        type = RecordType::Rectangle;
        dimensionCount = 2;
    } else if (tag == "CIRCLE") {
        type = RecordType::Circle;
        dimensionCount = 1;
    } else if (tag == "BOX") {
        type = RecordType::Box;
        dimensionCount = 3;
    } else if (tag == "SPHERE") {
        type = RecordType::Sphere;
        dimensionCount = 1;
    } else {
        throw std::invalid_argument("Неизвестный тип фигуры.");
    }

    double dimensions[3]{};
    for (int i = 0; i < dimensionCount; ++i) {
        if (!(input >> dimensions[i])) {
            throw std::invalid_argument("Отсутствует размер или неверный формат числа.");
        }
    }
    char extra{};
    if (input >> extra) {
        throw std::invalid_argument("После размеров обнаружены лишние данные.");
    }

    switch (type) {
        case RecordType::Rectangle:
            return std::make_unique<FlatFigure>(
                FlatFigure::Type::Rectangle, dimensions[0], dimensions[1]);
        case RecordType::Circle:
            return std::make_unique<FlatFigure>(FlatFigure::Type::Circle, dimensions[0]);
        case RecordType::Box:
            return std::make_unique<SolidFigure>(
                SolidFigure::Type::Box, dimensions[0], dimensions[1], dimensions[2]);
        case RecordType::Sphere:
            return std::make_unique<SolidFigure>(SolidFigure::Type::Sphere, dimensions[0]);
    }
    throw std::logic_error("Не удалось создать фигуру из записи.");
}

bool readFileLine(std::istream& in, std::string& line) {
    if (!std::getline(in, line)) {
        return false;
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    return true;
}
}

void Keeper::save(const std::filesystem::path& path) const {
    auto stagingDirectory = path;
    stagingDirectory += ".tmp";
    const auto stagingFile = stagingDirectory / "collection";

    // Свой временный каталог защищает чужой файл от перезаписи при совпадении имени.
    std::error_code error;
    if (!std::filesystem::create_directory(stagingDirectory, error)) {
        throw std::runtime_error(
            "Не удалось создать временный каталог рядом с файлом. Проверьте путь и права.");
    }

    try {
        std::ofstream out(stagingFile, std::ios::binary);
        if (!out) {
            throw std::runtime_error("Не удалось открыть временный файл для записи.");
        }
        out.imbue(std::locale::classic());
        out << fileHeader << '\n' << std::setprecision(std::numeric_limits<double>::max_digits10);
        for (std::size_t i = 0; i < size_; ++i) {
            items_[i]->writeRecord(out);
        }
        out << fileEnd << '\n';
        out.close();
        if (!out) {
            throw std::runtime_error("Не удалось полностью записать коллекцию.");
        }

        std::filesystem::rename(stagingFile, path, error);
        if (error) {
            throw std::runtime_error("Не удалось сохранить файл. Проверьте путь и права.");
        }
    } catch (...) {
        std::filesystem::remove(stagingFile, error);
        std::filesystem::remove(stagingDirectory, error);
        throw;
    }
    std::filesystem::remove(stagingDirectory, error);
}

void Keeper::load(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        throw std::runtime_error("Не удалось открыть файл коллекции.");
    }

    std::string line;
    if (!readFileLine(in, line) || line != fileHeader) {
        throw std::runtime_error("Неверный заголовок или неподдерживаемая версия файла.");
    }

    Keeper loaded;
    std::size_t lineNumber = 1;
    while (readFileLine(in, line)) {
        ++lineNumber;
        if (line == fileEnd) {
            if (readFileLine(in, line) || !in.eof() || in.bad()) {
                throw std::runtime_error("Файл содержит данные после END или произошла ошибка чтения.");
            }
            swap(loaded);
            return;
        }
        try {
            loaded.add(parseRecord(line));
        } catch (const std::exception& error) {
            throw std::runtime_error(
                "Строка " + std::to_string(lineNumber) + ": " + error.what());
        }
    }
    throw std::runtime_error("Не удалось прочитать файл целиком: отсутствует строка END.");
}
