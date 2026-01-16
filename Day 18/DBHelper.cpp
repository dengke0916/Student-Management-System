#include "DBHelper.h"
#include<iostream>
#include"sqlite3.h"

using namespace std;

DBHelper::DBHelper(): db_(nullptr) {}

DBHelper& DBHelper::getInstance()
{
	static DBHelper instance;
	return instance;
}
 
bool DBHelper::open(const string& dbFile)
{
	int rc = sqlite3_open(dbFile.c_str(), &db_);
	if (rc != SQLITE_OK)
	{
		cerr << "无法打开数据库：" << sqlite3_errmsg << endl;
		db_ = nullptr;
		return false;
	}

	cout << "数据库打开成功" << dbFile << endl;
	return true;
}

void DBHelper::close()
{
	if (db_)
	{
		sqlite3_close(db_);
		db_ = nullptr;
		cout << "数据库已关闭" << endl;
	}
}

bool DBHelper::execute(const string& sql)
{
	if (!db_)
	{
		cerr << "数据库未打开" << endl;
		return false;
	}

	char* errMsg = nullptr;
	int rc = sqlite3_exec(db_, sql.c_str(), nullptr, 0, &errMsg);
	if (rc != SQLITE_OK)
	{
		cerr << "SQL错误" << errMsg << endl;
		sqlite3_free(errMsg);
		return false;
	}
	return true;
}   

DBHelper::~DBHelper()
{
	close();
}

bool DBHelper::init()
{
	const char* sql = R"(
        CREATE TABLE IF NOT EXISTS Student (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            age INTEGER,
            major TEXT
        );
    )";
	return execute(sql);
}