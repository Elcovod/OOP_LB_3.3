#pragma once
#include <string>
#include <iostream>

class Money {

protected:
	int b500, b200, b100, b50, b20, b10, b5, b2, b1;
	int c50, c25, c10, c5, c2, c1;

public:
	int getB500() const { return b500; }
	int getB200() const { return b200; }
	int getB100() const { return b100; }
	int getB50() const { return b50; }
	int getB20() const { return b20; }
	int getB10() const { return b10; }
	int getB5() const { return b5; }
	int getB2() const { return b2; }
	int getB1() const { return b1; }

	int getC50() const { return c50; }
	int getC25() const { return c25; }
	int getC10() const { return c10; }
	int getC5() const { return c5; }
	int getC2() const { return c2; }
	int getC1() const { return c1; }

	//Setters з перевіркою (к-ість >= 0)
	bool setB500(int v);
	bool setB200(int v);
	bool setB100(int v);
	bool setB50(int v);
	bool setB20(int v);
	bool setB10(int v);
	bool setB5(int v);
	bool setB2(int v);
	bool setB1(int v);

	bool setC50(int v);
	bool setC25(int v);
	bool setC10(int v);
	bool setC5(int v);
	bool setC2(int v);
	bool setC1(int v);


	bool Init(int b500, int b200, int b100, int b50, int b20, int b10, int b5, int b2, int b1,
		int c50, int c25, int c10, int c5, int c2, int c1);
	void Read();
	void Display() const;


	Money();
	Money(int b500, int b200, int b100, int b50, int b20, int b10, int b5, int b2, int b1,
		int c50, int c25, int c10, int c5, int c2, int c1);
	Money(const Money& other);
	~Money();

	std::string toString() const;
	friend std::ostream& operator<<(std::ostream& out, const Money& m);
	friend std::istream& operator>>(std::istream& in, Money& m);
};