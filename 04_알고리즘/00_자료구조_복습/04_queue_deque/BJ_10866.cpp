#include <iostream>
#include <string>
#include <deque>

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	int n; cin >> n;
	deque<int> Deq;

	for (int i = 0; i < n; i++) {
		string cm;
		cin >> cm;
		if (cm == "push_front") {
			int x; cin >> x;
			Deq.push_front(x);
		}
		else if (cm == "push_back") {
			int x; cin >> x;
			Deq.push_back(x);
		}

		else if (cm == "pop_front") {
			if (!Deq.empty()) { 
				cout << Deq.front() << '\n';
				Deq.pop_front(); 
			}
			else { cout << "-1" << '\n'; }
		}
		else if (cm == "pop_back") {
			if (!Deq.empty()) {
				cout << Deq.back() << '\n';
				Deq.pop_back();
			}
			else { cout << "-1" << '\n'; }
		}
		else if (cm == "size") {
			cout << Deq.size() << '\n';
		}
		else if (cm == "empty") {
			cout << (Deq.empty() ? 1 : 0) << '\n';
		}	
		else if (cm == "front") {
			if (!Deq.empty())	cout << Deq.front() << '\n';
			else { cout << "-1" << '\n'; }
		}
		else if (cm == "back") {
			if (!Deq.empty())	cout << Deq.back() << '\n';
			else { cout << "-1" << '\n'; }
		}
	}


	return 0;
}