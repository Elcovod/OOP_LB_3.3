#include "Money.h"
#include <sstream>

Money::Money() {
	Init(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

Money::Money(int b500, int b200, int b100, int b50, int b20, int b10, int b5, int b2, int b1,
    int c50, int c25, int c10, int c5, int c2, int c1) {
    Init(b500, b200, b100, b50, b20, b10, b5, b2, b1, c50, c25, c10, c5, c2, c1);
}

Money::Money(const Money& other) {
    Init(other.b500, other.b200, other.b100, other.b50, other.b20, other.b10, other.b5, other.b2, other.b1,
        other.c50, other.c25, other.c10, other.c5, other.c2, other.c1);
}

Money::~Money() {
};

bool Money::Init(int _b500, int _b200, int _b100, int _b50, int _b20, int _b10, int _b5, int _b2, int _b1,
    int _c50, int _c25, int _c10, int _c5, int _c2, int _c1) {
    b500 = (_b500 >= 0) ? _b500 : 0; b200 = (_b200 >= 0) ? _b200 : 0; b100 = (_b100 >= 0) ? _b100 : 0;
    b50 = (_b50 >= 0) ? _b50 : 0;  b20 = (_b20 >= 0) ? _b20 : 0;  b10 = (_b10 >= 0) ? _b10 : 0;
    b5 = (_b5 >= 0) ? _b5 : 0;   b2 = (_b2 >= 0) ? _b2 : 0;   b1 = (_b1 >= 0) ? _b1 : 0;
    c50 = (_c50 >= 0) ? _c50 : 0;  c25 = (_c25 >= 0) ? _c25 : 0;  c10 = (_c10 >= 0) ? _c10 : 0;
    c5 = (_c5 >= 0) ? _c5 : 0;   c2 = (_c2 >= 0) ? _c2 : 0;   c1 = (_c1 >= 0) ? _c1 : 0;
    return true;
}

void Money::Read() {
    int v[15];
    std::cout << "Введiть 9 банкнот (500->1) та 6 монет (50->1) через пробiл:\n";
    for (int i = 0; i < 15; i++) std::cin >> v[i];
    Init(v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8], v[9], v[10], v[11], v[12], v[13], v[14]);
}

void Money::Display() const {
    std::cout << toString() << "\n";
}

std::string Money::toString() const {
    int totalKop = b500 * 50000 + b200 * 20000 + b100 * 10000 + b50 * 5000 + b20 * 2000 + b10 * 1000 +
        b5 * 500 + b2 * 200 + b1 * 100 + c50 * 50 + c25 * 25 + c10 * 10 + c5 * 5 + c2 * 2 + c1 * 1;
    int hryv = totalKop / 100;
    int kop = totalKop % 100;

    std::stringstream sout;
    sout << hryv << ",";
    if (kop < 10) sout << "0";
    sout << kop << " грн";
    return sout.str();
}

std::ostream& operator<<(std::ostream& os, const Money& m) {
    os << m.toString();
    return os;
}

std::istream& operator>>(std::istream& is, Money& m) {
    int v[15];
    for (int i = 0; i < 15; i++) is >> v[i];
    m.Init(v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8], v[9], v[10], v[11], v[12], v[13], v[14]);
    return is;
}