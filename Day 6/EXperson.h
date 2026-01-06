#pragma once
#include<iostream>
#include<string>
using namespace std;

class EXperson{
	private:
		string name;
		int age;

	public:
		EXperson(string n, int a);
		void displayinfo();
		void setage(int a);
		int getage();


};

