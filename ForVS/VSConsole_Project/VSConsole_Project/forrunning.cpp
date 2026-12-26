#include <iostream>
#include <vector>

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	int n; cin >> n;
	vector<int> Fib_0 = { 1,0 }, Fib_1 = { 0,1 };
	for (int i = 0; i < n; i++) {
		int x; cin >> x;

		// 반복문의 조건문이 안 맞으면 안 돌아서, ifelse 필요 X
		for (int j = Fib_0.size(); j <= x; j++) {
			int p_0 = Fib_0[j - 1] + Fib_0[j - 2];
			int p_1 = Fib_1[j - 1] + Fib_1[j - 2];
			Fib_0.push_back(p_0);
			Fib_1.push_back(p_1);
		cout << Fib_0[x] << " " << Fib_1[x] << '\n';
		}
	}

	return 0;
}