#include <iostream>
#include <string>
#include <stack>
#include <vector>

// answersheet을 따로 만들면서, 중간에 안 된다면 바로 NO로 끊기

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	int n; cin >> n;
	vector<int> input(n);
	stack<int> st;
	vector<char> answer;


	for (int i = 0; i < n; i++) {
		int x; cin >> x;
		if(st.empty())
	}
	return 0;
}