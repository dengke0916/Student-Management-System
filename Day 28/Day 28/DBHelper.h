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
	void displayALL();
	bool findById(int id, Students& student);
	bool deleteStudent(int id);
	bool updateStudent(const Students& student);
	void displayALLSortedByName();
	void displayALLSortedByAge(bool ascending);
	void shouStatistics();
	void exportToCSV(const string& filename);
private:
	DBHelper();
	sqlite3* db_;
};

