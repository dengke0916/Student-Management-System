#include<iostream>
#include<fstream>
#include<string>
#include<sstream>
using namespace std;
int main()
{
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