#include <iostream>
#include <string>

using namespace std;

int main() {
	string s;
	int b;

	cin >> s >> b;

	int result = 0;
	for (char c : s) 
	{
		int digit;
		if (c >= '0' && c <= '9')
			digit = 'c' - '0';
		else
			digit = 'c' - 'A' + 10;
		result = result * b + digit;
	}

	cout << result;

	return 0;
}