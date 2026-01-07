#include "EXperson.h"
#include<iostream>
#include<string>
using namespace std;

EXperson::EXperson(string n, int a):  name(n), age{ a }{}

void EXperson::displayinfo()
{
	cout << "姓名" << name <<' ' << "年龄" << age << endl;
}

void EXperson::setage(int a)
{
	if (a >= 0 && a <= 100)
		age = a;
	else cout << "无效的年龄";
}

int EXperson::getage()
{
	return age;
}