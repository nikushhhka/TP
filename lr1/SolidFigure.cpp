#include "SolidFigure.h"

#include <iostream>
#include <stdexcept>

namespace {
constexpr long double pi = 3.14159265358979323846L;

long double volume(SolidFigure::Type type, double first, double second, double third) {
    if (type == SolidFigure::Type::Box) {
        return static_cast<long double>(first) * second * third;
    }
    return (4.0L / 3.0L) * pi * first * first * first;
}
}

SolidFigure::SolidFigure() : Figure(Category::Solid), type_(Type::Box), first_(1), second_(1), third_(1) {
    std::cout << "[SolidFigure] конструктор по умолчанию\n";
}

SolidFigure::SolidFigure(Type type, double first, double second, double third) : Figure(Category::Solid) {
    setDimensions(type, first, second, third);
    std::cout << "[SolidFigure] конструктор с параметрами\n";
}

SolidFigure::SolidFigure(const SolidFigure& other)
    : Figure(other), type_(other.type_), first_(other.first_),
      second_(other.second_), third_(other.third_) {
    std::cout << "[SolidFigure] конструктор копирования\n";
}

SolidFigure::~SolidFigure() {
    std::cout << "[SolidFigure] деструктор\n";
}

const char* SolidFigure::getType() const {
    return type_ == Type::Box ? "Прямоугольный параллелепипед" : "Шар";
}

double SolidFigure::getFirst() const {
    return first_;
}

double SolidFigure::getSecond() const {
    return second_;
}

double SolidFigure::getThird() const {
    return third_;
}

double SolidFigure::getVolume() const {
    return static_cast<double>(volume(type_, first_, second_, third_));
}

void SolidFigure::setDimensions(Type type, double first, double second, double third) {
    checkDimension(first);
    switch (type) {
        case Type::Box:
            checkDimension(second);
            checkDimension(third);
            break;
        case Type::Sphere:
            second = 0;
            third = 0;
            break;
        default:
            throw std::invalid_argument("Неизвестный тип объёмной фигуры.");
    }
    checkResult(volume(type, first, second, third));
    type_ = type;
    first_ = first;
    second_ = second;
    third_ = third;
}

void SolidFigure::print(std::ostream& out) const {
    if (type_ == Type::Box) {
        out << "Длина: " << getFirst() << ", ширина: " << getSecond()
            << ", высота: " << getThird() << '\n';
    } else {
        out << "Радиус: " << getFirst() << '\n';
    }
    out << "Объём: " << getVolume() << '\n';
}

void SolidFigure::writeRecord(std::ostream& out) const {
    if (type_ == Type::Box) {
        out << "BOX " << first_ << ' ' << second_ << ' ' << third_ << '\n';
    } else {
        out << "SPHERE " << first_ << '\n';
    }
}

void SolidFigure::draw(std::ostream& out) const {
    out << "Проекция спереди:\n";
    if (type_ == Type::Box) {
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

std::unique_ptr<Figure> SolidFigure::clone() const {
    return std::make_unique<SolidFigure>(*this);
}
