#include <iostream>
#include <queue>
#include <functional>	// greater사용

using namespace std;

struct Human {	// struct : 멤버가 기본 public (class와 차이는 이것뿐) → public: 불필요
	int weight, height;
	Human(int w, int h) : weight(w), height(h) {};

	// this : a, Human h : b 이다.
	// a.weight < b.weight 가 true라면, 'b가 무겁다'는 의미다.
	// 또 true라면, sort와 반대로, 'a가 앞으로 올 필요 없다'(sort라면 a가 앞)
	// 즉, '몸무게가 무겁다'면, '가벼운 애(a)가 앞으로 올 필요 없다' 이므로, "내림차순"이다.
	bool operator() (const Human& a,const Human& b) const {
		return a.weight < b.weight;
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

	// 3. 구조체 : Human의 operator< 기준 (weight가 큰 쪽이 top)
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