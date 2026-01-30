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
    cout<<  "6.Display All Students(Sorted by Name)\n";
    cout << "7.Display All Students(Sorted by Age ASC)\n";
    cout << "8.Display All Students(Sorted by Age DESC)\n";
    cout << "9.Show Statistics(total people and average age)\n";
    cout << "10.Export to CSV\n";
    cout << "0. Exit\n";
}

int main()
{
    Logger::log(INFO, "=== Student Management System Starting ===");

    DBHelper& dbHelper = DBHelper::getInstance();
    if (!dbHelper.open("students.db")) return 1;
    if (!dbHelper.init()) return 1;

    StudentsManager manager(dbHelper);
    int choice;

    do
    {

        showMenu();
        choice = InputUtils::getIntInput("Choose an option: ");

        switch (choice)
        {
        case 1:
        {
            manager.addStudent();
            break;

        }
        case 2:
        {
            manager.displayALL();
            break;
        }
        case 3:
        {
            manager.findById();
            break;
        }
        case 4:
        {
            manager.deleteStudent();
            break;
        }
        case 5:
        {
            manager.updateStudent();
            break;
        }
        case 6:
        {
            manager.displayALLSortedByName();
            break;
        }
        case 7:
        {
            manager.displayALLSortedByAge(true);
            break;
        }
        case 8:
        {
            manager.displayALLSortedByAge(false);
            break;
        }
        case 9:
        {
            manager.shouStatistics();
            break;
        }
        case 10:
        {
            manager.exportToCSV();
            break;
        }
        case 0:
        {
            cout << "Good Bye!" << endl;
            break;
        }
        default:
            cout << "Invalid choice.\n";


        }

    } while (choice != 0);

    Logger::log(INFO, "=== Student Management System Exited Normally ===");
    return 0;
}