#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	int N, M; cin >> N >> M;

	map<string, int> dic_map;
	vector<string> dic_vec;

	for (int i = 1; i <= N; i++) { // 포켓몬 번호로도 씀 -> 1부터 시작
		string name; cin >> name;
		dic_map.insert(make_pair(name, i));
		dic_vec.push_back(name);
	}
	// 삽입 : vector라면 O(1), set나 map이면 O(log N)

	for (int i = 0; i < M; i++) {
		string sch; cin >> sch;
		if (isdigit(sch[0])) {	// idx -> value찾기 : vector = O(1), map = O(N)
			// => idx로 찾는걸, map에서 O(log N)이 될 수 없나... -> value로 map찾기는 대체로 힘듬
			// => 설계에서, vector를 한번 더 써서 담아두기
			cout << dic_vec.at(stoi(sch) - 1) << '\n';
		}
		else {					// value -> idx 찾기 : vector = O(N), map = O(log N)
			cout << dic_map.find(sch)->second << '\n';
		}

	}

	return 0;
}