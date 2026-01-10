#include<iostream>
#include"sqlite3.h"

using namespace std;

int main()
{
	sqlite3* db = nullptr;
	int rc;
	char* errMsg = nullptr;

	//打开/创建数据库文件
	rc = sqlite3_open("students.db", &db);
	if (rc != SQLITE_OK)
	{
		cerr << "无法打开数据库: " << sqlite3_errmsg(db) <<endl;
		return 1;
	}

	cout<< "成功打开数据库 students.db" <<endl;

	//执行CREATLE TABLE 语句
	const char* createtableSQL =
		"CREATE TABLE IF NOT EXISTS Students ("
		"id INTEGER PRIMARY KEY AUTOINCREMENT, "
		"name TEXT NOT NULL, "
		"age INTEGER, "
		"gender TEXT, "
		"major TEXT);";

	rc = sqlite3_exec(db, createtableSQL, nullptr, nullptr, &errMsg);
	 if(rc!=SQLITE_OK)
	 {
		 cerr << "CREATE TABLE错误: " << errMsg <<endl;
		 
	 }
	 else  cout << "Students 表创建成功（或已存在）" <<endl;
	 
	 //执行INSERT INTO语句
	 const char* insertSQLs[] = {
	"INSERT INTO Students (name, age, gender, major) VALUES ('will', 20, 'male', 'computer science');",
	"INSERT INTO Students (name, age, gender, major) VALUES ('mike', 21, 'male', 'math');",
	"INSERT INTO Students (name, age, gender, major) VALUES ('alice', 19, 'female', 'physical');"
	 };

	 int num = 3;
	 for (int i = 0; i < num; i++)
	 {
		 rc = sqlite3_exec(db, insertSQLs[i], nullptr, nullptr, &errMsg);
		 if (rc != SQLITE_OK)
		 {
			 cerr << "INSERT错误: " << errMsg << endl;
		 }
		 else cout << "插入记录成功：" << insertSQLs[i] << endl;
	 }

	 //关闭数据库
	 sqlite3_close(db);
	 cout << "数据库已关闭" << endl;

	return 0;
}