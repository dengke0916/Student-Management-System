#pragma once
#include<iostream>
#include<string>
using namespace std;
class Students
{
private:
	int id;
	string name;
	int age;
	string major;

public:
	Students();
	Students(int id, const string& name, int age, const string& major);

	int getId() const;
	string getName() const;
	int getAge() const;
	string getMajor() const;
	
	void setId(int newId);               
	void setName(const std::string& newName); 
	void setAge(int newAge);              
	void setMajor(const std::string& newMajor);

	void printInfo() const;
	string toCSV() const;


};

