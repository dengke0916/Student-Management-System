#pragma once
#include<iostream>
#include <string>
using namespace std;

struct sqlite3;

class DBHelper
{
public:
	static DBHelper& getInstance();

	DBHelper(const DBHelper&) = delete;
	DBHelper& operator=(const DBHelper&) = delete;

	bool open(const string& dbFile);

	void close();

	bool execute(const string& sql);

	~DBHelper();
	bool init();

private:
	DBHelper();
	sqlite3* db_;
};

