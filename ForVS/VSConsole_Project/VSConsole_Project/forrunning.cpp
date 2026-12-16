#include <iostream>
#include <string>
#include <stack>
#include <vector>

// answersheet을 따로 만들면서, 중간에 안 된다면 바로 NO로 끊기

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	int n; cin >> n;
	int count = 1;
	stack<int> st;
	vector<char> answersheet;

	for (int i = 0; i < n; i++) {
		int x; cin >> x;

		if (count <= x) {
			if (st.empty() || st.top() <= x) {
				while (x != count - 1) {
					st.push(count++);
					answersheet.push_back('+');
				}
				st.pop();
				answersheet.push_back('-');
			}
			else {
				while (x == st.top()) {
					st.pop();
					answersheet.push_back('-');
				}
				st.pop();
				answersheet.push_back('-');
			}
		}
		else { // count > x
			if (st.empty() || st.top() < x) {
				cout << "NO";
				return 0;
			}
			else { // st.top >= x
				while (x != st.top()) {
					cout << st.top() <<'\n';
					st.pop();
					answersheet.push_back('-');
				}
				st.pop();
				answersheet.push_back('-');
			}
		}
	}

	for (int i = 0; i < answersheet.size();i++) {
		cout << answersheet[i];
		if (i != answersheet.size() - 1) { cout << '\n'; }
	}

	return 0;
}