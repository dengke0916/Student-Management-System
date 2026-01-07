#include<iostream>
#include<fstream>
#include<string>
#include<sstream>
using namespace std;
int main()
{
	ofstream fout("student.csv");
	if (!fout.is_open())
	{
		cerr << "无法打开文件进行写入！" << endl;
		return 1;
	}

	fout << "姓名,年龄,专业" << endl;
	string name, major;
	int age;
	for (int i = 0; i < 2; i++)
	{
		cout << "请输入第" << i + 1 << "个学生的姓名：";
		cin >> name;
		cout << "请输入专业：";
		cin >> major;
		cout << "请输入年龄：";
		cin >> age;
		fout << name << "," << age << "," << major << endl;
	}

	fout.close();
	cout << "学生信息已录入students.csv" << endl;


	ifstream fin("students.csv");
	if (!fin.is_open())
	{
		cerr << "无法打开文件进行读入！" << endl;
		return 1;
	}

	string line;
	getline(fin, line);//第一个是列名，直接丢弃；

	while (getline(fin, line))
	{
		
		stringstream ss(line);
		string name, major;
		int age=0;

		getline(ss, name, ',');
		ss >> age;
		ss.ignore();
		getline(ss, major);
		cout << "姓名：" << name << "专业：" << major << "年龄：" << age << endl;
	}
	
	fin.close();

	cout << "读students.csv完成" << endl;
	return 0;
}