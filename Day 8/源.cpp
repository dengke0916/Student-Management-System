#include<iostream>
#include<fstream>
using namespace std;
int main()
{
	ofstream fout("students.csv");
	if (!fout.is_open())
	{
		cerr << "无法打开文件进行写入！" << endl;
		return 1;
	}

	fout << "姓名，年龄，专业" << endl;
	fout << "张三，20，计算机科学" << endl;
	fout << "李四，19，软件工程" << endl;
	fout << "王五，21，信息技术" << endl;

	fout.close();

	cout << "写入students.csv完成" << endl;
	return 0;
}