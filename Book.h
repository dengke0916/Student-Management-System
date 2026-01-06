#pragma once
#include <iostream>
using namespace std;

class Book{
private:
	string title;
	string author;
	double price;

public:
	Book(string a, string b, double c);
	void printinfo();
	void getprice();
};

