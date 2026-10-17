#pragma once

#include "Figure.h"

class SolidFigure : public Figure {
public:
    enum class Type { Box, Sphere };

    SolidFigure();
    explicit SolidFigure(Type type, double first, double second = 0, double third = 0);
    SolidFigure(const SolidFigure& other);
    ~SolidFigure() override;

    const char* getType() const override;
    double getFirst() const;
    double getSecond() const;
    double getThird() const;
    double getVolume() const;
    void setDimensions(Type type, double first, double second = 0, double third = 0);

    void print(std::ostream& out) const override;
    void writeRecord(std::ostream& out) const override;
    void draw(std::ostream& out) const override;
    std::unique_ptr<Figure> clone() const override;

private:
    Type type_;
    double first_;
    double second_;
    double third_;
};
