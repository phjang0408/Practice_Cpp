#include <iostream>
#include <string>

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	string st; cin >> st;
	string::iterator it = st.end();
	int n; cin >> n;
	for (int i = 0; i < n; i++) {
		char CMD; cin >> CMD;
		if (CMD == 'L' && it !=st.begin()) {
			it = prev(it);
		}
		else if (CMD == 'D' && it != st.end()) {
			it = next(it);
		}
		else if (CMD == 'B' && it != st.begin()) {
			st.erase(prev(it--));
		}
		else if (CMD == 'P') {
			char what_to_insert; cin >> what_to_insert;
			st.insert(it++, what_to_insert);
		}
	}
	cout << st;

	return 0;
}	// 시간 초과 : erase와 insert가 O(n)이라서 발생.