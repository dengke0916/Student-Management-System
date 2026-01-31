#include<iostream>
#include"Students.h"
#include"DBHelper.h"
#include"sqlite3.h"

int main() {
    DBHelper& dbHelper = DBHelper::getInstance();
    if (!dbHelper.open("students.db")) return 1;
    if (!dbHelper.init()) return 1;

    Students s(0, "DengKe", 21, "authentic technology");
    if (dbHelper.addStudent(s)) {
        std::cout << "添加成功，学生ID: " << s.getId() << std::endl;
    }
    else {
        std::cout << "添加失败" << std::endl;
    }

    dbHelper.close();
    return 0;
}