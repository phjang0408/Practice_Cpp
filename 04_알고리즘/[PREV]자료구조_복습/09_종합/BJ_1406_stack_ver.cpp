#include <iostream>
#include <string>
#include <stack>

using namespace std;

// string의 erase와 insert는 O(n)이라서 시간 초과 발생.
// stack을 2개 이용하여 이를 O(1)으로 해결.
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	string st; cin >> st;
	stack<char> Left, Right;
	for (char ch : st) {
		Left.push(ch);
	}

	int n; cin >> n;
	for (int i = 0; i < n; i++) {
		char CMD; cin >> CMD;
		if (CMD == 'L' && !Left.empty()) {
			Right.push(Left.top());
			Left.pop();
		}
		else if (CMD == 'D' && !Right.empty()) {
			Left.push(Right.top());
			Right.pop();
		}
		else if (CMD == 'B' && !Left.empty()) {
			Left.pop();
		}
		else if (CMD == 'P') {
			char insert_char; cin >> insert_char;
			Left.push(insert_char);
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

	return 0;
}