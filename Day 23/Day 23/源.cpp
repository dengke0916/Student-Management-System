#include<iostream>
#include"Students.h"
#include"DBHelper.h"
#include"sqlite3.h"
using namespace std;

int main()
{
	DBHelper& dbHelper = DBHelper::getInstance();
	if (!dbHelper.open("students.db")) return 1;
	if (!dbHelper.init()) return 1;
	int updateId,age;
	string name,major;
	cout << "请输入待更新ID： " << endl;
	cin >> updateId;
	
	Students student2;
	//查询是否存在待更新ID
	if (!dbHelper.findById(updateId, student2))
	{
		cout << "ID " << updateId << "not found" << endl;
	}
	else
	{
		cout << "find ID " << updateId << " successfully" << endl;
	}
	//输入待更新数据
	cout << "请输入新 name age major： " << endl;
	cin >> name >> age >> major;
	Students student1(updateId, name, age, major);
	
	//更新数据项
    if (!dbHelper.updateStudent(student1))
	{
		cout<<"update failed : ID "<<updateId<<endl;
	}
	else
	{
		cout << "update ID :"<<updateId<<" successfully" << endl;
	}

	return 0;
}