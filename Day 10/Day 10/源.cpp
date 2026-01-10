#include <iostream>
#include "sqlite3.h"
using namespace std;

int main()
{
	sqlite3* db = nullptr;
	int rc;
	char* errMsg = nullptr;

	// 1. 打开（或创建）数据库 test.db
	rc = sqlite3_open("test.db", &db);
	if (rc != SQLITE_OK)
	{
		cerr << "无法打开数据库 test.db" << endl;
		return 1;
	}
	else
	{
		cout << "成功打开数据库 test.db" << endl;
	}
	
	// 2. 执行SQL：创建表 t（如果不存在）
	const char* sql= "CREATE TABLE IF NOT EXISTS t(id INTEGER PRIMARY KEY, name TEXT);";
	rc = sqlite3_exec(db, sql, nullptr,nullptr, &errMsg);
	if (rc != SQLITE_OK)
	{
		cerr << "SQL错误：" << errMsg << endl;
	}
	else
	{
		cout << "表 t 创建成功（或已存在）" << endl;
	}
	
	// 3. 关闭数据库
	sqlite3_close(db);
	cout << "数据库已关闭" << endl;
	return 0;
}