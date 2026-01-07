#include<iostream>
#include<string>
using namespace std;

int main()
{
	string firstname = "张";
	string lastname = "三";
	string fullname = firstname + lastname;
	cout << "姓名: " << fullname << endl;

	string school = "清华大学";
	size_t pos = school.find("清华");
	if (pos != string::npos)
	{
		cout << "找到子串: " << school.substr(pos, 4) << endl;
	}

	string greeting = "Hello World";
	greeting.replace(6, 5, "C++");
	cout << greeting << endl;
	return 0;
}