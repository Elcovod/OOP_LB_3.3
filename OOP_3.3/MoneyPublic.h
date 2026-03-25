#pragma once
#include "Money.h"

class MoneyPublic : public Money { // відкрите успадкування
public:
    MoneyPublic();
    MoneyPublic(int b500, int b200, int b100, int b50, int b20, int b10,
        int b5, int b2, int b1,
        int c50, int c25, int c10, int c5, int c2, int c1);
    MoneyPublic(const MoneyPublic& other);
    ~MoneyPublic();

    MoneyPublic& operator=(const MoneyPublic& other);
    MoneyPublic  operator+(const MoneyPublic& other) const;
    MoneyPublic  operator*(double factor) const;

    MoneyPublic& operator++();  
    MoneyPublic  operator++(int);
    MoneyPublic& operator--();  
    MoneyPublic  operator--(int);

    operator std::string() const;

    // operator<< та operator>> НЕ визначаємо — успадковуються від Money

    friend MoneyPublic operator-(const MoneyPublic& a, const MoneyPublic& b);
};