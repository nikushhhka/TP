#pragma once

#include "Figure.h"

class FlatFigure : public Figure {
public:
    enum class Type { Rectangle, Circle };

    FlatFigure();
    explicit FlatFigure(Type type, double first, double second = 0);
    FlatFigure(const FlatFigure& other);
    ~FlatFigure() override;

    const char* getType() const override;
    double getFirst() const;
    double getSecond() const;
    double getArea() const;
    void setDimensions(Type type, double first, double second = 0);

    void print(std::ostream& out) const override;
    void writeRecord(std::ostream& out) const override;
    void draw(std::ostream& out) const override;
    std::unique_ptr<Figure> clone() const override;

private:
    Type type_;
    double first_;
    double second_;
};
