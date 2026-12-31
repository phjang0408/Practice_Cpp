#include <iostream>
#include <string>
#include <stack>

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	while (true) {
		string str;
		stack<char> Par;
		bool isTrue = true;
		getline(cin, str, '.');
		if (str.length() == 0)	break;

		for (int i = 0; i < str.length(); i++) {
			if (str[i] == '[') {
				Par.push('[');
			}
			else if (str[i] == '(') {
				Par.push('(');
			}

			else if (str[i] == ']') {
				if (!Par.empty()) {
					if (Par.top() != '[') {
						isTrue = false;
						break;
					}
					else {
						Par.pop();
					}
				}
				else {
					isTrue = false;
					break;
				}
			}
			else if (str[i] == ')') {
				if (!Par.empty()) {
					if (Par.top() != '(') {
						isTrue = false;
						break;
					}
					else {
						Par.pop();
					}
				}
				else {
					isTrue = false;
					break;
				}
			}
		}

		if (isTrue && Par.empty()) {
			cout << "yes\n";
		}
		else {
			cout << "no\n";
		}
		cin.ignore();
	}


	return 0;
}