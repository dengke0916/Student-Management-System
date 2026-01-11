#include<iostream>
#include"sqlite3.h"
using namespace std;

static int Callback(void* NotUsed, int argc, char** argv, char** azColName)
{
	for (int i = 0; i < argc; i++)
	{
		cout << azColName[i] << ": " << (argv[i] ? argv[i] : "NULL") << "\t";
	}

	cout << endl;
	return 0;
}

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


	//执行查询操作
	const char* sql = "SELECT * FROM Students;";
	cout << "从 Students 表中查询数据中..."<<endl;

	rc = sqlite3_exec(db, sql, Callback, 0, &errMsg);

	if (rc != SQLITE_OK) {
		std::cerr << "查询错误: " << errMsg << std::endl;
		sqlite3_free(errMsg);
	}
	else {
		std::cout << "操作成功" << std::endl;
	}
	//关闭数据库
	sqlite3_close(db);
	return 0;
}