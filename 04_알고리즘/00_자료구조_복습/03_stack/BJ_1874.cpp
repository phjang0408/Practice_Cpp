#include <iostream>
#include <string>
#include <stack>
#include <vector>

// answersheet을 따로 만들면서, 중간에 안 된다면 바로 NO로 끊기
// 처음에 틀린 것: 이미 push된 x인데 top이 x보다 크면, x가 나올 때까지 다른 수를 pop함
//   → pop = 그 수를 출력하는 것이라 수열이 달라짐 (반례 5 / 3 1 5 2 4 → 빈 스택에서 top() 호출)
//   → 이미 push된 x는 "바로 top에 있어야만" 꺼낼 수 있음: st.empty() || st.top() != x 면 NO

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	int n; cin >> n;
	int count = 1;
	stack<int> st;
	vector<char> answersheet;

	for (int i = 0; i < n; i++) {
		int x; cin >> x;

		if (count <= x) { // x가 아직 push 안 됨 → x까지 push하고 pop
			// 스택 안의 수는 모두 count보다 작음 → st.top() <= x 는 항상 참이라 따로 검사할 필요 없음
			while (x != count - 1) {
				st.push(count++);
				answersheet.push_back('+');
			}
			st.pop();
			answersheet.push_back('-');
		}
		else { // count > x : x는 이미 push됨 → 바로 top에 있어야만 꺼낼 수 있음
			if (st.empty() || st.top() != x) { // empty()를 앞에 → 빈 스택이면 top()까지 안 감 (단락 평가)
				cout << "NO";
				return 0;
			}
			st.pop();
			answersheet.push_back('-');
		}
	}

	for (int i = 0; i < answersheet.size();i++) {
		cout << answersheet[i];
		if (i != answersheet.size() - 1) { cout << '\n'; }
	}

	return 0;
}