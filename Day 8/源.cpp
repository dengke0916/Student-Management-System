#include<iostream>
#include<fstream>
#include<string>
using namespace std;
int main()
{
	ifstream fin("text.txt");
	if (!fin.is_open())
	{
		cerr << "无法打开文件进行读取！" << endl;
		return 1;
	}

	string line;
	while (getline(fin, line))
	{
         cout << line << endl;
	}
    
	fin.close();
	return 0;
}