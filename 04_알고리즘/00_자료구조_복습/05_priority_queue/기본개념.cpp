#include <iostream>
#include <queue>
#include <functional>	// greater사용

using namespace std;

class Human {
public:
	int weight, height;
	Human(int w, int h) : weight(w), height(h) {};


	bool operator<(const Human& h) const {	// "<"를 오버로딩, a < b가 true라면, b가 a보다 top 쪽 (우선순위가 높다)
		return this->weight < h.weight;	// weight가 큰 쪽이 top
	}
};


int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	
	priority_queue<int> pq;	// default로 '가장 큰 값'이 top
	priority_queue<int, vector<int>, greater<int>> L_pq;	// 가장 작은값이 top
	// 즉, priority_queue<int> pq; 는 priority_queue<int, vector<int>, less<int>> pq; 인 셈이다.

	// 1. 최대 힙 (기본)
	pq.push(4);
	pq.push(2);
	pq.push(10);
	pq.push(8);
	pq.push(6);

	// queue와 같은 컨테이너 -> 순회 시 범위반복, 인덱스 접근 불가
	while (!pq.empty()) {
		cout << pq.top() << ' ';	// 10 8 6 4 2
		pq.pop();
	}
	cout << '\n';

	// 2. 최소 힙 (greater) : 같은 값을 넣어도 작은 값부터
	for (int x : {4, 2, 10, 8, 6}) L_pq.push(x);

	while (!L_pq.empty()) {
		cout << L_pq.top() << ' ';	// 2 4 6 8 10
		L_pq.pop();
	}
	cout << '\n';

	// 3. 클래스 : Human의 operator< 기준 (weight가 큰 쪽이 top)
	priority_queue<Human> H_pq;
	H_pq.push(Human(60, 170));
	H_pq.push(Human(80, 160));
	H_pq.push(Human(50, 190));
	H_pq.push(Human(70, 175));

	while (!H_pq.empty()) {
		cout << H_pq.top().weight << ' ';	// 80 70 60 50
		H_pq.pop();
	}
	cout << '\n';

	return 0;
}