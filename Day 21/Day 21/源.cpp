#include<iostream>
#include"sqlite3.h"
#include"Students.h"
#include"DBHelper.h"
using namespace std;

int main()
{
	DBHelper& dbHelper = DBHelper::getInstance();
	if (!dbHelper.open("students.db")) return 1;
	if (!dbHelper.init()) return 1;

	int searchId;
	cin >> searchId;
	Students student;
	if (dbHelper.findById(searchId, student))
	{
		cout << "Student found:" << endl;
		cout << "ID: " << student.getId() << ", Name: " << student.getName()
		<< ", Age: " << student.getAge() << ", Major: " << student.getMajor() << endl;
	}
	else
	{
		cout << "Student with ID " << searchId << " not found." << endl;
	}

	return 0;
}