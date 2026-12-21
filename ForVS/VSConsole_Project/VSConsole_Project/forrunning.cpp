#include <iostream>
#include <queue>
#include <functional>

using namespace std;

struct cmp {
	bool operator()(const int& a, const int& b) const {
		int x = a > 0 ? a : -a; int y = b > 0 ? b : -b;
		if (x == y)	return a > b;
		return x > y;
	}
};

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	priority_queue<int, vector<int>, cmp> pq;

	int N; cin >> N;
	for (int i = 0; i < N; i++) {
		int x; cin >> x;
		if (x == 0) {
			if (pq.empty()) { cout << "0\n"; }
			else {
				cout << pq.top() << '\n';
				pq.pop();
			}
		}
		else {
			pq.push(x);
		}
	}

	return 0;
}