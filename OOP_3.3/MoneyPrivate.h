#pragma once
#include "Money.h"

class MoneyPrivate : private Money { // закрите успадкування
public:
    MoneyPrivate();
    MoneyPrivate(int b500, int b200, int b100, int b50, int b20, int b10,
        int b5, int b2, int b1,
        int c50, int c25, int c10, int c5, int c2, int c1);
    MoneyPrivate(const MoneyPrivate& other);
    ~MoneyPrivate();

    MoneyPrivate& operator=(const MoneyPrivate& other);
    MoneyPrivate  operator+(const MoneyPrivate& other) const;
    MoneyPrivate  operator*(double factor) const;

    MoneyPrivate& operator++();
    MoneyPrivate  operator++(int);
    MoneyPrivate& operator--();
    MoneyPrivate  operator--(int);

    operator std::string() const;

    // при закритому успадкуванні базовий operator<< стає невидимим, тому перевизначаю свій
    friend std::ostream& operator<<(std::ostream& os, const MoneyPrivate& m);
    friend std::istream& operator>>(std::istream& is, MoneyPrivate& m);
    friend MoneyPrivate operator-(const MoneyPrivate& a, const MoneyPrivate& b);
};