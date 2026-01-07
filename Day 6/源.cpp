#include<iostream>
#include"EXperson.h"
using namespace std;

int main()
{
	EXperson p1("jonason", 22);
	p1.displayinfo();
	
	p1.setage(2);
	
	p1.displayinfo();

	cout <<"当前的年龄是：" << p1.getage();
	return 0;
}