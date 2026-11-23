#pragma once

#include <iosfwd>
#include <string>

class NOTE {
public:
    NOTE();
    NOTE(std::string surname, std::string name, std::string phone,
         int day, int month, int year);
    NOTE(const NOTE& other);
    ~NOTE();

    NOTE& operator=(const NOTE& other);
    bool operator<(const NOTE& other) const;

    const std::string& getSurname() const;
    const std::string& getName() const;
    const std::string& getPhone() const;
    int getDay() const;
    int getMonth() const;
    int getYear() const;

    void setSurname(std::string surname);
    void setName(std::string name);
    void setPhone(std::string phone);
    void setBirthday(int day, int month, int year);

    friend std::istream& operator>>(std::istream& in, NOTE& note);
    friend std::ostream& operator<<(std::ostream& out, const NOTE& note);

private:
    std::string surname_;
    std::string name_;
    std::string phone_;
    int birthday_[3] = {1, 1, 2000}; // День, месяц, год.

    void swap(NOTE& other) noexcept;
    void log(const char* operation) const;
    static void checkText(const std::string& value, const char* field);
};
