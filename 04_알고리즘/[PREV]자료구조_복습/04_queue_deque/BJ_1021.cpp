#include <iostream>
#include <deque>
#include <vector>

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	int n, hope_count; cin >> n >> hope_count;
	int total_count = 0;
	deque<int> Deq;

	for (int i = 1; i <= n; i++) {
		Deq.push_back(i);
	}

	while (hope_count != 0) {
		int x; cin >> x;
		// Deq 사이즈의 절반 -> 이하면 2번쭉해서 마지막에 1번
		int idx = -1;

		for (int i = 0; i < Deq.size(); i++) {
			if (x == Deq.at(i)) { idx = i;  break; }
		}

		if (idx <= (Deq.size() / 2)) {
			while (x != Deq.front()) {
				int ToMove = Deq.front();
				Deq.pop_front();
				Deq.push_back(ToMove);
				
				total_count += 1;
			}
		}
		else {
			while (x != Deq.front()) {
				int ToMove = Deq.back();
				Deq.pop_back();
				Deq.push_front(ToMove);

				total_count += 1;
			}
		}

		Deq.pop_front(); // 1번 연산
		hope_count -= 1;
	}
	cout << total_count;

	return 0;
}