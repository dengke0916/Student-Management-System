#include "Person.h"
#include<iostream>
Person::Person(std::string n, int a):name(n),age(a) {}
void Person::printInfo() {
	std::cout << "Name:" << name <<" " << "Age:" << age << std::endl;
}