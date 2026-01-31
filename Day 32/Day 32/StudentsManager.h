#pragma once
#include"DBHelper.h"
class StudentsManager
{
private:
	DBHelper& dbHelper_;
public:
	explicit StudentsManager(DBHelper& dbHelper);

	void addStudent();
	void displayAll();
	void findById();
	void deleteStudent();
	void updateStudent();
	void displayAllSortedByName();
	void displayAllSortedByAge(bool ascending);
	void showStatistics();
	void exportToCSV();
};

