#pragma once
#include<iostream>
#include <string>
using namespace std;

class Students;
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

	bool addStudent(Students& student);
	void displayAll();
	bool findById(int id, Students& student);
	bool deleteStudent(int id);
	bool updateStudent(const Students& student);
	void displayAllSortedByName();
	void displayAllSortedByAge(bool ascending);
	void showStatistics();
	void exportToCSV(const string& filename);
private:
	DBHelper();
	sqlite3* db_;
};

