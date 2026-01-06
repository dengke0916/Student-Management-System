#include "Person.h"
#include<iostream>
using namespace std;

Person::Person(string n, int a):name(n),age(a) {}
void Person:: printInfo() {
	cout << "Name:" << name <<" " << "Age:" << age <<endl;
	return;
}