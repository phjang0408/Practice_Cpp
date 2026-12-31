#include <bits/stdc++.h>

using namespace std;

void PrintV(const vector<int> v) {
	for (int i = 0; i < v.size(); i++) {
		cout << v[i] << " ";
	}
	cout << '\n';
}

int main() {
	int a[3] = { 1,2,3 };
	vector<int> v;

	for (int i = 0; i < 3; i++) {
		v.push_back(a[i]);
	}
	do {
		PrintV(v);
	} while (next_permutation(v.begin(), v.end()));

	cout << "---------------\n";
	v.clear();

	for (int i = 2; i >= 0; i--) {
		v.push_back(a[i]);
	}
	do {
		PrintV(v);
	} while (prev_permutation(v.begin(), v.end()));

	return 0;
}
/* do while에다가, 조건식에 next_permutation이나 prev_permutation
이 패턴을 주로 기억한다. */