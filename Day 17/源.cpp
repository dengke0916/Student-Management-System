#include<iostream>
#include<string>
#include <vector>
#include"Students.h";
using namespace std;

int main()
{
    cout << "=== Students 类功能测试 ===" << endl;

    // 1. 测试默认构造函数
    cout << "\n1. 测试默认构造函数：" << endl;
    Students s1;
    s1.printInfo();  // 应该输出默认值：ID=0, Name="", Age=0, Major=""

    // 2. 测试全参构造函数
    cout << "\n2. 测试全参构造函数：" << endl;
    Students s2(1, "Alice", 20, "Computer Science");
    s2.printInfo();  // 应该输出：ID=1, Name="Alice", Age=20, Major="Computer Science"

    // 3. 测试 Getter 方法
    cout << "\n3. 测试 Getter 方法：" << endl;
    cout << "ID: " << s2.getId() << endl;
    cout << "Name: " << s2.getName() << endl;
    cout << "Age: " << s2.getAge() << endl;
    cout << "Major: " << s2.getMajor() << endl;

    // 4. 测试 Setter 方法
    cout << "\n4. 测试 Setter 方法：" << endl;
    s1.setId(2);
    s1.setName("Bob");
    s1.setAge(22);
    s1.setMajor("Mathematics");
    s1.printInfo();  // 应该输出：ID=2, Name="Bob", Age=22, Major="Mathematics"

    // 5. 测试 toCSV() 方法
    cout << "\n5. 测试 toCSV() 方法：" << endl;
    string csv1 = s1.toCSV();
    string csv2 = s2.toCSV();
    cout << "s1 CSV: " << csv1 << endl;  // 应该输出：2,Bob,22,Mathematics
    cout << "s2 CSV: " << csv2 << endl;  // 应该输出：1,Alice,20,Computer Science

    // 6. 测试多个学生对象（为后续功能扩展做准备）
    cout << "\n6. 测试多个学生对象管理：" << endl;
    vector<Students> students;
    students.push_back(s1);
    students.push_back(s2);

    for (const auto& s : students) {
        s.printInfo();
        cout << "CSV: " << s.toCSV() << endl;
    }

    cout << "\n=== 所有测试完成 ===" << endl;
	return 0;
}