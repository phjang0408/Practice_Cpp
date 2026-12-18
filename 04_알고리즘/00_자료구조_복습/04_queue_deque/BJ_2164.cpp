#include <iostream>
#include <queue>

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	int n; cin >> n;
	queue<int> Cards;
	for (int i = 1; i <= n; i++) {
		Cards.push(i);
	}
	while (Cards.size() != 1) {
		Cards.pop();

		if (Cards.size() == 1) {
			break;
		}

		int x = Cards.front();
		Cards.pop();
		Cards.push(x);
	}
	cout << Cards.front();
	return 0;
}