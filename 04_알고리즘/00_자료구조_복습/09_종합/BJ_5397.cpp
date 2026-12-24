#include <iostream>
#include <stack>
#include <string>

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	int n; cin >> n;

	for (int i = 0; i < n; i++) {
		stack<char> Left, Right;
		string passw; cin >> passw;

		for (char ch : passw) {
			if (ch == '<') {
				if (Left.empty())	continue;
				Right.push(Left.top());
				Left.pop();
			}
			else if (ch == '>') {
				if (Right.empty())	continue;
				Left.push(Right.top());
				Right.pop();
			}
			else if (ch == '-') {
				if (Left.empty())	continue;
				Left.pop();
			}
			else {
				Left.push(ch);
			}
		}
		while (!Left.empty()) {
			Right.push(Left.top());
			Left.pop();
		}
		while (!Right.empty()) { 
			cout << Right.top();
			Right.pop();
		}
		cout << '\n';
	}

	return 0;
}