#include<iostream>
#include"Students.h";
#include"DBHelper.h";
#include"sqlite3.h"
using namespace std;

int main()
{
	DBHelper& dbHelper = DBHelper::getInstance();
	if (!dbHelper.open("students.db")) return 1;
	if (!dbHelper.init()) return 1;

	int deleteId;
	cin >> deleteId;

	if (dbHelper.deleteStudent(deleteId))
	{
		cout << "成功删除id = " << deleteId << " 的数据项" << endl;
	}
	else
	{
		cout << "删除失败" << endl;
	}
	return 0;
}