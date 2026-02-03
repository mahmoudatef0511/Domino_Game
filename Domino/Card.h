#pragma once
#include <iostream>
using namespace std;

class Card
{
private:
	int num1, num2;
public:
	Card() :num1(-1), num2(-1) {}
	Card(int num1, int num2) : num1(num1), num2(num2) {}
	void setNum1(int num1) {
		this->num1 = num1;
	}
	void setNum2(int num2) {
		this->num2 = num2;
	}
	int getNum1() {
		return num1;
	}
	int getNum2() {
		return num2;
	}
	void swap() {
		int temp = num1;
		num1 = num2;
		num2 = temp;
	}
	void draw() {
		cout << "[ " << num1 << ", " << num2 << " ]";
	}
};

