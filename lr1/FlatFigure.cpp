#include "FlatFigure.h"

#include <iostream>
#include <stdexcept>

namespace {
constexpr long double pi = 3.14159265358979323846L;

long double area(FlatFigure::Type type, double first, double second) {
    if (type == FlatFigure::Type::Rectangle) {
        return static_cast<long double>(first) * second;
    }
    return pi * first * first;
}
}

FlatFigure::FlatFigure() : type_(Type::Rectangle), first_(1), second_(1) {
    std::cout << "[FlatFigure] конструктор по умолчанию\n";
}

FlatFigure::FlatFigure(Type type, double first, double second) : Figure(Category::Flat) {
    setDimensions(type, first, second);
    std::cout << "[FlatFigure] конструктор с параметрами\n";
}

FlatFigure::FlatFigure(const FlatFigure& other)
    : Figure(other), type_(other.type_), first_(other.first_), second_(other.second_) {
    std::cout << "[FlatFigure] конструктор копирования\n";
}

FlatFigure::~FlatFigure() {
    std::cout << "[FlatFigure] деструктор\n";
}

const char* FlatFigure::getType() const {
    return type_ == Type::Rectangle ? "Прямоугольник" : "Круг";
}

double FlatFigure::getFirst() const {
    return first_;
}

double FlatFigure::getSecond() const {
    return second_;
}

double FlatFigure::getArea() const {
    return static_cast<double>(area(type_, first_, second_));
}

void FlatFigure::setDimensions(Type type, double first, double second) {
    checkDimension(first);
    switch (type) {
        case Type::Rectangle:
            checkDimension(second);
            break;
        case Type::Circle:
            second = 0;
            break;
        default:
            throw std::invalid_argument("Неизвестный тип плоской фигуры.");
    }
    checkResult(area(type, first, second));
    type_ = type;
    first_ = first;
    second_ = second;
}

void FlatFigure::print(std::ostream& out) const {
    if (type_ == Type::Rectangle) {
        out << "Длина: " << getFirst() << ", ширина: " << getSecond() << '\n';
    } else {
        out << "Радиус: " << getFirst() << '\n';
    }
    out << "Площадь: " << getArea() << '\n';
}

void FlatFigure::writeRecord(std::ostream& out) const {
    if (type_ == Type::Rectangle) {
        out << "RECT " << first_ << ' ' << second_ << '\n';
    } else {
        out << "CIRCLE " << first_ << '\n';
    }
}

void FlatFigure::draw(std::ostream& out) const {
    if (type_ == Type::Rectangle) {
        out << "+-------+\n"
               "|       |\n"
               "+-------+\n";
    } else {
        out << "  ***\n"
               " *   *\n"
               "*     *\n"
               " *   *\n"
               "  ***\n";
    }
}

std::unique_ptr<Figure> FlatFigure::clone() const {
    return std::make_unique<FlatFigure>(*this);
}
