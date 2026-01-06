#include<iostream>
using namespace std;

bool is_prime(int a)
{
	for (int i = 2; i <= a / i; i++)
	{
		if (a % 2 == 0) return false;
	}

	return true;
}

int main()
{

	int a;
	cin >> a;
	if (is_prime(a)) cout << "Yes";
	else cout << "No";
	return 0;
}