#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	int n, m; cin >> n >> m;

	unordered_set<string> NotListen;
	vector<string> NL_NS;

	for (int i = 0; i < n; i++) {
		string Lname; cin >> Lname;
		NotListen.insert(Lname);
	}
	for (int i = 0; i < m; i++) {
		string Sname; cin >> Sname;
		if (NotListen.find(Sname) != NotListen.end()) {
			NL_NS.push_back(Sname);
		}
	}
	sort(NL_NS.begin(), NL_NS.end());
	cout << NL_NS.size() << '\n';

	for (string name : NL_NS) {
		cout << name << '\n';
	}

	return 0;
}