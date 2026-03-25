#include "MoneyPrivate.h"

MoneyPrivate::MoneyPrivate() : Money() {}
MoneyPrivate::MoneyPrivate(int b500, int b200, int b100, int b50, int b20, int b10, int b5, int b2, int b1,
    int c50, int c25, int c10, int c5, int c2, int c1)
    : Money(b500, b200, b100, b50, b20, b10, b5, b2, b1, c50, c25, c10, c5, c2, c1) {
}
MoneyPrivate::MoneyPrivate(const MoneyPrivate& other) : Money(other) {}
MoneyPrivate::~MoneyPrivate() {}

MoneyPrivate& MoneyPrivate::operator=(const MoneyPrivate& other) {
    Money::operator=(other);
    return *this;
}

MoneyPrivate MoneyPrivate::operator+(const MoneyPrivate& other) const {
    MoneyPrivate result;
    result.Init(b500 + other.b500, b200 + other.b200, b100 + other.b100,
        b50 + other.b50, b20 + other.b20, b10 + other.b10,
        b5 + other.b5, b2 + other.b2, b1 + other.b1,
        c50 + other.c50, c25 + other.c25, c10 + other.c10,
        c5 + other.c5, c2 + other.c2, c1 + other.c1);
    return result;
}

MoneyPrivate MoneyPrivate::operator*(double factor) const {
    MoneyPrivate result;
    result.Init((int)(b500 * factor), (int)(b200 * factor), (int)(b100 * factor),
        (int)(b50 * factor), (int)(b20 * factor), (int)(b10 * factor),
        (int)(b5 * factor), (int)(b2 * factor), (int)(b1 * factor),
        (int)(c50 * factor), (int)(c25 * factor), (int)(c10 * factor),
        (int)(c5 * factor), (int)(c2 * factor), (int)(c1 * factor));
    return result;
}

MoneyPrivate& MoneyPrivate::operator++() { this->c1++; return *this; }
MoneyPrivate MoneyPrivate::operator++(int) { MoneyPrivate temp(*this); this->c1++; return temp; }
MoneyPrivate& MoneyPrivate::operator--() { if (this->c1 > 0) this->c1--; return *this; }
MoneyPrivate MoneyPrivate::operator--(int) { MoneyPrivate temp(*this); if (this->c1 > 0) this->c1--; return temp; }

MoneyPrivate::operator std::string() const {
    return Money::toString();
}

MoneyPrivate operator-(const MoneyPrivate& a, const MoneyPrivate& b) {
    int _b500 = a.b500 - b.b500; if (_b500 < 0) _b500 = 0;
    int _b200 = a.b200 - b.b200; if (_b200 < 0) _b200 = 0;
    int _b100 = a.b100 - b.b100; if (_b100 < 0) _b100 = 0;
    int _b50 = a.b50 - b.b50;   if (_b50 < 0)  _b50 = 0;
    int _b20 = a.b20 - b.b20;   if (_b20 < 0)  _b20 = 0;
    int _b10 = a.b10 - b.b10;   if (_b10 < 0)  _b10 = 0;
    int _b5 = a.b5 - b.b5;     if (_b5 < 0)   _b5 = 0;
    int _b2 = a.b2 - b.b2;     if (_b2 < 0)   _b2 = 0;
    int _b1 = a.b1 - b.b1;     if (_b1 < 0)   _b1 = 0;

    int _c50 = a.c50 - b.c50;   if (_c50 < 0)  _c50 = 0;
    int _c25 = a.c25 - b.c25;   if (_c25 < 0)  _c25 = 0;
    int _c10 = a.c10 - b.c10;   if (_c10 < 0)  _c10 = 0;
    int _c5 = a.c5 - b.c5;     if (_c5 < 0)   _c5 = 0;
    int _c2 = a.c2 - b.c2;     if (_c2 < 0)   _c2 = 0;
    int _c1 = a.c1 - b.c1;     if (_c1 < 0)   _c1 = 0;

    return MoneyPrivate(_b500, _b200, _b100, _b50, _b20, _b10, _b5, _b2, _b1,
        _c50, _c25, _c10, _c5, _c2, _c1);
}

std::ostream& operator<<(std::ostream& os, const MoneyPrivate& m) {
    os << std::string(m); // викликаємо operator std::string()
    return os;
}

std::istream& operator>>(std::istream& is, MoneyPrivate& m) {
    is >> (Money&)m; // кастуємо до базового класу і викликаємо його operator>>
    return is;
}