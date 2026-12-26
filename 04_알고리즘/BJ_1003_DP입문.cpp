#include <iostream>
#include <vector>

using namespace std;
/*
1. dp[i]가 무엇을 뜻하는지 정한다.	-> 0출력 횟수, 1출력 횟수 -> 두 개 세워야 함.
2. 점화식을 세운다.					-> a(n) = a(n-1) + a(n-2), n >= 2
3. 초기값을 정한다.					-> fib(0) -> 1, 0 / fib(1) -> 0, 1
4. 작은 것부터 채운다.*/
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