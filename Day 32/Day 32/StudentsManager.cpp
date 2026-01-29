#include "StudentsManager.h"
#include"DBHelper.h"
#include"Students.h"
#include"Utils.h"
using namespace std;

StudentsManager::StudentsManager(DBHelper& dbHelper)
    : dbHelper_(dbHelper) {}

// 添加学生，从用户输入获取数据并调用数据库添加函数
void StudentsManager::addStudent()
{
    string name = InputUtils::getNonEmptyStringInput("Enter student name: ");
    int age = InputUtils::getBoundedIntInput("Enter student age: ", 0, 150);
    string major = InputUtils::getNonEmptyStringInput("Enter student major: ");

    Students s(0,name,age,major);
    dbHelper_.addStudent(s);
    cout << "Student added successfully.\n";
}

// 显示所有学生记录
void StudentsManager::displayALL() 
{
    dbHelper_.displayALL(); 
}

// 根据用户输入的 ID 查找学生
void StudentsManager::findById()
{
    int id = InputUtils::getIntInput("Enter ID to find: ");
    Students s;
    dbHelper_.findById(id,s);
}

// 根据用户输入的 ID 删除学生
void StudentsManager::deleteStudent()
{
    int id = InputUtils::getIntInput("Enter ID to delete: ");
    dbHelper_.deleteStudent(id);
}

// 根据用户输入的 ID 和新信息更新学生
void StudentsManager::updateStudent()
{
    int id = InputUtils::getIntInput("Enter ID to update: ");
    string name = InputUtils::getNonEmptyStringInput("Enter new name: ");
    int age = InputUtils::getBoundedIntInput("Enter new age: ", 0, 150);
    string major = InputUtils::getNonEmptyStringInput("Enter new major: ");
    Students s(id, name, age, major);
    dbHelper_.updateStudent(s);
    cout << "Student updated successfully.\n";
}

// 按姓名升序排列并显示学生
void StudentsManager::displayALLSortedByName()
{
    dbHelper_.displayALLSortedByName(); 
}

/*
 * 按年龄排序并显示学生
 * ascending 为 true 表示升序，false 表示降序
 */
void StudentsManager::displayALLSortedByAge(bool ascending)
{   
    dbHelper_.displayALLSortedByAge(ascending);
}

// 显示学生人数、平均年龄等统计信息
void StudentsManager::shouStatistics()
{
    dbHelper_.shouStatistics();
}

// 将学生数据导出为 CSV 文件
void StudentsManager::exportToCSV()
{
    string filename = InputUtils::getNonEmptyStringInput(
        "Enter CSV filename (default: students.csv): "
    );
    if (filename.empty()) {
        filename = "students.csv";
    }
    dbHelper_.exportToCSV(filename);
}

