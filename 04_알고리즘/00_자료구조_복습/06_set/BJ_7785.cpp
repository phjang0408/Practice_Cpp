#include <iostream>
#include <string>
#include <set>

using namespace std;

struct cmp {

	bool operator()(const string& a, const string& b) const {
		return a > b;
	}
};

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	set<string, cmp> List_G;
	int n; cin >> n;

	for (int i = 0; i < n; i++) {
		string name, task; cin >> name >> task;
		if (task == "enter") {
			List_G.insert(name);
		}
		else if (task == "leave") {
			List_G.erase(name);
		}
	}

	for (auto it = List_G.begin(); it != List_G.end(); it++) {
		cout << *it << '\n';
	}

	return 0;
}