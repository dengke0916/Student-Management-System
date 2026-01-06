#include "EXperson.h"
#include<iostream>
#include<string>
using namespace std;

EXperson::EXperson(string n, int a):  name(n), age{ a }{}

void EXperson::displayinfo()
{
	cout << "ÐÕÃû" << name <<' ' << "ÄêÁä" << age << endl;
}

void EXperson::setage(int a)
{
	age = a;
}

int EXperson::getage()
{
	return age;
}