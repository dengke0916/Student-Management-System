#pragma once
#include"DBHelper.h"
class StudentsManager
{
     private:
         DBHelper& dbHelper_;
     public:
         explicit StudentsManager(DBHelper& dbHelper);

		 void addStudent();
		 void displayALL();
		 void findById();
		 void deleteStudent();
		 void updateStudent();
		 void displayALLSortedByName();
		 void displayALLSortedByAge(bool ascending);
		 void shouStatistics();
		 void exportToCSV();
};

