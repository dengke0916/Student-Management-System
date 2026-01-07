#include<iostream>
#include<string>
#include<vector>
using namespace std;

int main()
{
	vector<string> names;
	names.push_back("邓可");
	cout << "当前容量：" << names.capacity() << endl;
	names.push_back("邓琴");
	cout << "当前容量：" << names.capacity() << endl;
	names.push_back("光头强");
	cout << "当前容量：" << names.capacity() << endl;

	cout << "学生名单" << endl;
	for (int i = 0; i < names.size(); i++)
	{
		cout <<i+1<< "." << names[i] << endl;
	}

	cout << "\n1.访问第二个学生 " << names[1] << endl;
	cout << "\n2.用at访问第三个学生 " << names.at(2) << endl;

	cout << "\n3.遍历名单: " << endl;
	for (const string& name : names)
	{
		cout << name << " ";
	}
	cout << endl;

	names.pop_back();
	cout << "\n4.删除后名单: " << endl;
	for (const string& name : names)
	{
		cout << name << " ";
	}
	cout << endl;

	if (names.size() >= 2)
	{
		names.erase(names.begin()+1);
	}

	cout << "\n5.删除第二次后名单: " << endl;
	for (const string& name : names)
	{
		cout << name << " ";
	}
	cout << endl;

	cout << "\n6. vector容量信息: " << endl;
	cout << "当前元素个数：" << names.size() << endl;
	cout << "当前容量：" << names.capacity() << endl;
	return 0; 
}