#include "Figure.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

Figure::Figure() {
    std::cout << "[Figure] конструктор по умолчанию\n";
}

Figure::Figure(Category category) : category_(category) {
    std::cout << "[Figure] конструктор с параметрами\n";
}

Figure::Figure(const Figure& other) : category_(other.category_) {
    std::cout << "[Figure] конструктор копирования\n";
}

Figure::~Figure() {
    std::cout << "[Figure] деструктор\n";
}

Figure::Category Figure::getCategory() const {
    return category_;
}

void Figure::checkDimension(double value) {
    if (!std::isfinite(value) || value <= 0) {
        throw std::invalid_argument("Размер должен быть конечным положительным числом.");
    }
}

void Figure::checkResult(long double value) {
    if (!std::isfinite(value) || value <= 0 || value > std::numeric_limits<double>::max() ||
        static_cast<double>(value) == 0) {
        throw std::range_error("Площадь или объём выходит за диапазон типа double.");
    }
}

std::ostream& operator<<(std::ostream& out, const Figure& figure) {
    out << figure.getType();
    if (figure.getCategory() == Figure::Category::Flat) {
        out << " (плоская фигура)\n";
    } else {
        out << " (объёмная фигура)\n";
    }
    figure.print(out);
    figure.draw(out);
    return out;
}
