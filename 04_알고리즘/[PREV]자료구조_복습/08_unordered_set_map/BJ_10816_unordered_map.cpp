#include <iostream>
#include <unordered_map>

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	unordered_map<int, int> Cards;

	int n; cin >> n;
	for (int i = 0; i < n; i++) {
		int x; cin >> x;
		Cards[x]++;
	}
	int m;  cin >> m;
	for (int i = 0; i < m; i++) {
		int x; cin >> x;
        auto it = Cards.find(x);
		if (it != Cards.end()){
            cout << it->second << " ";
		}
		else {
			cout << "0 ";
		}
	}

	return 0;
}
// map           : 메모리 	24932KB, 시간 :	491ms
// unordered_map : 메모리 	23424KB, 시간 :	250ms