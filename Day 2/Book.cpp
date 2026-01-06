#include "Book.h"
#include<iostream>
using namespace std;

Book::Book(string a, string b, double c):title(a), author(b),price(c) {}
void Book::printinfo()
{
	cout << title << ' ' << author << ' ' << price << endl;
}

void Book::getprice()
{
	cout << price << endl;
}
