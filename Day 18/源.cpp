#include<iostream>
#include"DBHelper.h"
using namespace std;

int main()
{
	static DBHelper& dbhelper = DBHelper::getInstance();

	if (!dbhelper.open("students.db"))
	{
		return 1;
	}

	if (!dbhelper.init())
	{
		return 1;
	}

	cout << "数据库初始化成功" << endl;
	dbhelper.close();
	return 0;
}