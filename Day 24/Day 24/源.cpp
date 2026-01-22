#include<iostream>
#include"Students.h"
#include"DBHelper.h"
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
        cin >> choice;

        switch (choice)
        {
            case 1:
            {
                string name, major;
                int age;
                cout << "Enter name: ";
                cin >> name;
                cout << "Enter age: ";
                cin >> age;
                cin.ignore();
                cout << "Enter major: ";
                getline(cin, major);

                Students s(0,name, age, major);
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
                int id;
                cout << "Enter ID: ";
                cin >> id;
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
                int id;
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
                int updateId, age;
                string name, major;
                cout << "请输入待更新ID： " << endl;
                cin >> updateId;

                Students student2;
                //查询是否存在待更新ID
                if (!dbHelper.findById(updateId, student2))
                {
                    cout << "ID " << updateId << "not found" << endl;
                    break;
                }
                
                //输入待更新数据
                cout << "请输入新 name age major： " << endl;
                cin >> name >> age >> major;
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