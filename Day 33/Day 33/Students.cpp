#include "Students.h"
#include<iostream>
#include<string>
using namespace std;

Students::Students()
	:id(0), name(""), age(0), major("")
{

}

Students::Students(int id, const string& name, int age, const string& major)
	: id(id), name(name), age(age), major(major)
{

}

int Students::getId() const
{
	return id;
}

string Students::getName() const
{
	return name;
}

int Students::getAge() const
{
	return age;
}

string Students::getMajor() const
{
	return major;
}

void Students::setId(int newId)
{
	id = newId;
}

void Students::setName(const string& newName)
{
	name = newName;
}

void Students::setAge(int newAge)
{
	age = newAge;
}

void Students::setMajor(const string& newMajor)
{
	major = newMajor;
}

void Students::printInfo() const
{
	cout << "ID: " << id
		<< ", Name: " << name
		<< ", Age: " << age
		<< ", Major: " << major << endl;
}

string Students::toCSV() const
{
	return to_string(id) + ',' + name + ',' + to_string(age) + "," + major;
}