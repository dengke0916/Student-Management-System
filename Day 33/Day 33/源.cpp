#include<iostream>
#include<string>
#include"Students.h"
#include"DBHelper.h"
#include"Utils.h"
#include"Logger.h"
#include"StudentsManager.h"
#include"sqlite3.h"
using namespace std;

void showMenu()
{
	cout << "\n=== Student Management System ===\n";
	cout << "1. Add Student\n";
	cout << "2. Display All Students\n";
	cout << "3. Find Student By ID\n";
	cout << "4. Delete Student By ID\n";
	cout << "5. Update Student By ID\n";
	cout << "6.Display All Students(Sorted by Name)\n";
	cout << "7.Display All Students(Sorted by Age ASC)\n";
	cout << "8.Display All Students(Sorted by Age DESC)\n";
	cout << "9.Show Statistics(total people and average age)\n";
	cout << "10.Export to CSV\n";
	cout << "0. Exit\n";
}

void demo() {
	Logger::log(INFO, "=== Starting Demo ===");

	DBHelper& dbHelper = DBHelper::getInstance();
	if (!dbHelper.open("students.db")) return;
	if (!dbHelper.init()) return;

	StudentsManager manager(dbHelper);

	// 需要交互的部分：添加3个学生
	cout << "\n=== 添加3个示例学生（请按提示输入）===\n";
	for (int i = 1; i <= 3; i++) {
		cout << "\n--- 添加第" << i << "个学生 ---\n";
		manager.addStudent();
	}

	cout << "\n=== 显示所有学生 ===\n";
	manager.displayAll();

	cout << "\n=== 按姓名排序显示 ===\n";
	manager.displayAllSortedByName();

	cout << "\n=== 按年龄升序排序 ===\n";
	manager.displayAllSortedByAge(true);

	cout << "\n=== 按年龄降序排序 ===\n";
	manager.displayAllSortedByAge(false);

	cout << "\n=== 显示统计信息 ===\n";
	manager.showStatistics();

	cout << "\n=== 导出到CSV文件 ===\n";
	manager.exportToCSV();

	Logger::log(INFO, "=== Demo Completed ===");
}

int main()
{
	demo();
	return 0;
}