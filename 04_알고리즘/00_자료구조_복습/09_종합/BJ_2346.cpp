#include <iostream>
#include <deque>

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	
	int n; cin >> n;
	deque<pair<int,int>> ballon;

	for (int i = 1; i <= n; i++) {
		int x; cin >> x;
		ballon.push_back(make_pair(x,i));
	}

	while (!ballon.empty()) {
		int move = ballon.front().first;
		if (move > 0) {
			move--;
			cout << ballon.front().second << " ";
			ballon.pop_front();

			if (ballon.empty())	break;

			while (move != 0) {
				ballon.push_back(ballon.front());
				ballon.pop_front();
				move--;
			}
		}
		else if (move < 0) {
			cout << ballon.front().second << " ";
			ballon.pop_front();

			if (ballon.empty())	break;

			while (move != 0) {
				ballon.push_front(ballon.back());
				ballon.pop_back();
				move++;
			}
		}
	}


	return 0;
}
