#pragma once

#include <iosfwd>
#include <memory>

class Figure {
public:
    enum class Category { Flat, Solid };

    Figure();
    explicit Figure(Category category);
    Figure(const Figure& other);
    virtual ~Figure();

    Category getCategory() const;
    virtual const char* getType() const = 0;
    virtual void print(std::ostream& out) const = 0;
    virtual void writeRecord(std::ostream& out) const = 0;
    virtual void draw(std::ostream& out) const = 0;
    virtual std::unique_ptr<Figure> clone() const = 0;

protected:
    static void checkDimension(double value);
    static void checkResult(long double value);

private:
    Category category_ = Category::Flat;
};

std::ostream& operator<<(std::ostream& out, const Figure& figure);
