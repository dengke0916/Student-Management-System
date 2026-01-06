#include<iostream>
#include"EXperson.h"
using namespace std;

int main()
{
	EXperson p1("jonason", 22);
	p1.displayinfo();
	p1.setage(18);
	p1.displayinfo();
	return 0;
}