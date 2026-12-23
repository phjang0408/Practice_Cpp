#include <iostream>
#include <string>
#include <set>

using namespace std;


int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	int T; cin >> T;
	for (int i = 0; i < T; i++) {
		int k; cin >> k;
		multiset<int> Q;	// 동일한 점수가 되는 점.
		for (int j = 0; j < k; j++) {
			char cmd;
			int number;
			cin >> cmd >> number;

			if (cmd == 'I') { 
				Q.insert(number); 
			}
			else if (cmd == 'D' && !Q.empty()) { // 삭제 -> 최소가 앞, 최대가 뒤
				if (number == 1) {
					Q.erase(std::prev(Q.end())); // prev(end())로 순방향 반복자를 사용. 반복자로 erase하면 multiset도 하나만 삭제
				}
				else if (number == -1) {
					Q.erase(Q.begin());
				}

			}
		}
		// 출력
		
		if (Q.empty()) { cout << "EMPTY\n"; }
		else {
			cout << *Q.rbegin() << " " << *Q.begin() << '\n';
		}
	}

	return 0;
}
// 메모리 	49088KB, 시간 :	1190ms