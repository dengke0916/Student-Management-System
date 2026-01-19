#include<iostream>
#include"Students.h"
#include"DBHelper.h"
#include"sqlite3.h"
using namespace std;

int main()
{
	DBHelper& dbHelper = DBHelper::getInstance();
	if (!dbHelper.open("students.db"))
	{
		cerr << "打开数据库失败" << sqlite3_errmsg << endl;
		return  1;
	}

	if (!dbHelper.init())
	{
		cerr << "打开/创建表失败" << sqlite3_errmsg << endl;
		return  1;
	}

	dbHelper.displayALL();
	return 0;
}