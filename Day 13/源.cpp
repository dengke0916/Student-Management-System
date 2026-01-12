#include<iostream>
#include"sqlite3.h"
using namespace std;

int main()
{
	sqlite3* db = nullptr;
	char* errMsg = nullptr;
	int rc;
	//打开数据库
	rc = sqlite3_open("students.db", &db);
	if (rc != SQLITE_OK)
	{
		cerr << "无法打开数据库：" << sqlite3_errmsg(db) << endl;
		return 1;
	}
	else cout << "成功打开数据库：" << endl;


	
	//更新数据库
	const char* sql_update = "UPDATE students SET age=99 WHERE id=1;";
	rc = sqlite3_exec(db, sql_update, nullptr, 0, &errMsg);

	if (rc != SQLITE_OK) {
		cerr << "更新错误: " << errMsg <<endl;
	}
	else {
		cout << "更新成功" <<endl;
	}

	//删除数据
	const char* sql_delete = "DELETE FROM students WHERE id=3;";
	rc = sqlite3_exec(db, sql_delete, nullptr, 0, &errMsg);

	if (rc != SQLITE_OK) {
		cerr << "删除错误: " << errMsg << endl;
	}
	else {
		cout << "删除成功" << endl;
	}

	//关闭数据库
	sqlite3_close(db);
	return 0;
}