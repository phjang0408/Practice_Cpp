#include <iostream>
#include <queue>
#include <functional>	// greater사용

using namespace std;

class Human {
public:
	int weight, height;
	Human(int w, int h) : weight(w), height(h) {};


	bool operator<(const Human& h) const {	// "<"를 오버로딩, a < b가 true라면, b가 top이다.
		return this->weight < h.weight;	// weight가 큰 쪽이 top
	}
};


int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	
	priority_queue<int> pq;	// default로 '가장 큰 값'이 top
	priority_queue<int, vector<int>, greater<int>> L_pq;	// 가장 작은값이 top
	// 즉, 23번줄은 priority_queue<int, vector<int>, less<int>> pq; 인 셈이다.
	// 순위는 절대값의 크기를 기준

	pq.push(4);
	pq.push(2);
	pq.push(10);
	pq.push(8);
	pq.push(6);

	// queue와 같은 컨테이너 -> 순회 시 범위반복, 인덱스 접근 불가
	while (!pq.empty()) {	
		cout << pq.top() << '\n';
		pq.pop();
	}
	

	return 0;
}