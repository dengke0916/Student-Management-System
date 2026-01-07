#include<iostream>
#include<fstream>
using namespace std;
int main()
{
	ofstream fout("text.txt");
	if (!fout.is_open())
	{
		cout << "无法打开文件进行写入！" << endl;
		return 1;
	}

	fout << "Hello File!" << endl;
	fout.close();
	cout << "写入完成";

	return 0;
}