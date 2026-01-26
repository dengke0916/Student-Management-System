#include "StudentsManager.h"
#include"DBHelper.h"
#include"Students.h"
#include"Utils.h"
using namespace std;

StudentsManager::StudentsManager(DBHelper& dbHelper)
    : dbHelper_(dbHelper) {}

void StudentsManager::addStudent()
{
    string name = InputUtils::getNonEmptyStringInput("Enter student name: ");
    int age = InputUtils::getBoundedIntInput("Enter student age: ", 0, 150);
    string major = InputUtils::getNonEmptyStringInput("Enter student major: ");

    Students s(0,name,age,major);
    dbHelper_.addStudent(s);
    cout << "Student added successfully.\n";
}

void StudentsManager::displayALL() 
{
    dbHelper_.displayALL(); 
}

void StudentsManager::findById()
{
    int id = InputUtils::getIntInput("Enter ID to find: ");
    Students s;
    dbHelper_.findById(id,s);
}

void StudentsManager::deleteStudent()
{
    int id = InputUtils::getIntInput("Enter ID to delete: ");
    dbHelper_.deleteStudent(id);
}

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

void StudentsManager::displayALLSortedByName()
{
    dbHelper_.displayALLSortedByName(); 
}

void StudentsManager::displayALLSortedByAge(bool ascending)
{   
    dbHelper_.displayALLSortedByAge(ascending);
}

void StudentsManager::shouStatistics()
{
    dbHelper_.shouStatistics();
}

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

