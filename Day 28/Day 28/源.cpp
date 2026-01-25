#include<iostream>
#include<string>
#include"Students.h"
#include"DBHelper.h"
#include"sqlite3.h"
using namespace std;

int getIntInput(const string& prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        cin >> value;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            cout << "Invalid input, please enter a number.\n";
        }
        else
        {
            cin.ignore();
            return value;
        }
    }
}

int getBoundedIntInput(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        value = getIntInput(prompt);
        if (value >= minVal && value <= maxVal) {
            return value;
        }
        else {
            cout << "Please enter a number between " << minVal << " and " << maxVal << ".\n";
        }
    }
}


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
    cout << "Choose an option: ";
}

int main()
{
    DBHelper& dbHelper = DBHelper::getInstance();
    if (!dbHelper.open("students.db")) return 1;
    if (!dbHelper.init()) return 1;

    int choice;

    do
    {
        showMenu();
        choice = getIntInput("Choose an option: ");

        switch (choice)
        {
        case 1:
        {
            string name, major;
            int age;
            cout << "Enter name: ";
            cin >> name;
            cout << "Enter age: ";
            age = getBoundedIntInput("Enter age: ", 10, 100);
            cin.ignore();
            cout << "Enter major: ";
            getline(cin, major);

            Students s(0, name, age, major);
            if (dbHelper.addStudent(s)) {
                cout << "Add success.\n";
            }
            else {
                cout << "Add failed.\n";
            }
            break;

        }
        case 2:
        {
            dbHelper.displayALL();
            break;
        }
        case 3:
        {
            cout << "Enter ID: ";
            int id = getBoundedIntInput("Enter ID: ", 1, 1000000);
            Students s;
            if (dbHelper.findById(id, s))
            {
                cout << "Found: " << s.getId() << ", "
                    << s.getName() << ", " << s.getAge() << ", "
                    << s.getMajor() << endl;
            }
            else
            {
                cout << "Not found.\n";
            }
            break;
        }
        case 4:
        {
            int id = getBoundedIntInput("Enter ID: ", 1, 1000000);
            cout << "Enter ID: ";
            cin >> id;
            if (dbHelper.deleteStudent(id))
            {
                cout << "Delete success.\n";
            }
            else
            {
                cout << "Delete failed.\n";
            }
            break; 
        }
        case 5:
        {
            int updateId= getBoundedIntInput("Enter ID to update: ", 1, 1000000);
            cout << "请输入待更新ID： " << endl;

            Students student2;
            //查询是否存在待更新ID
            if (!dbHelper.findById(updateId, student2))
            {
                cout << "ID " << updateId << "not found" << endl;
                break;
            }

            //输入待更新数据
            cout << "请输入新 name age major： " << endl;
            int age;
            string name, major;
            cin >> name;
            age = getBoundedIntInput("Enter new age: ", 10, 100);
            cin.ignore();
            cout << "Enter new major: ";
            getline(cin, major);
            Students student1(updateId, name, age, major);

            //更新数据项
            if (!dbHelper.updateStudent(student1))
            {
                cout << "update failed : ID " << updateId << endl;
            }
            else
            {
                cout << "update ID :" << updateId << " successfully" << endl;
            }

            break;
        }
        case 6:
        {
            dbHelper.displayALLSortedByName();
            break;
        }
        case 7:
        {
            dbHelper.displayALLSortedByAge(true);
            break;
        }
        case 8:
        {
            dbHelper.displayALLSortedByAge(false);
            break;
        }
        case 9:
        {
            dbHelper.shouStatistics();
            break;
        }
        case 10:
        {
            dbHelper.exportToCSV("students.csv");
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


    return 0;
}