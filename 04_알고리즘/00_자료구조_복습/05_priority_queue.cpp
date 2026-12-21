// [자료구조 복습] 05. priority_queue — 단계 마무리 정리
// 푼 문제: BJ 11279 최대 힙, BJ 1927 최소 힙, BJ 11286 절댓값 힙
// 개념 코드: 05_priority_queue/기본개념.cpp
// 개념 정리: Notion [C++] 자료구조 / 05_priority_queue
// 자세한 기록: ../메모장.md
//
// 시간복잡도 (N = 원소 개수)
//   push, pop                 O(log N)   (힙: 트리 높이만큼 올라가거나 내려감)
//   top, empty, size          O(1)       (루트가 항상 우선순위가 가장 높은 값)
//   연산 N번 (11279 등)       O(N log N)

#include <iostream>
#include <queue>
#include <vector>
#include <functional>   // greater
#include <cstdlib>      // abs
using namespace std;

// 2. 기준 자체를 바꾸려면: 비교 기준만 담은 struct + operator() — BJ 11286
//    - int끼리의 <는 새로 정의할 수 없음 (operator<(int, int)는 컴파일 에러)
//      → 기준을 타입 "안"(operator<)이 아니라 타입 "밖"(비교용 struct)에 만든다
//    - <> 안에는 타입만 들어감 → 함수가 아니라, 함수처럼 부를 수 있는 struct (함수 객체, Functor)
//      less, greater도 이렇게 만든 struct → cmp는 "직접 만든 less"
//    - true의 의미는 less와 같음: cmp(a, b)가 true면 a가 아래, b가 top 쪽
//    - 동점일 때의 기준까지 끝까지 쓰기 (sort의 비교 함수와 같음)
//    - 끝의 const: pq는 없어도 컴파일되지만, set·map의 비교자는 없으면 컴파일 에러 → 습관처럼 붙이기
//    - int처럼 작은 타입은 const int& 대신 값으로 받아도 됨
struct cmpAbs {
    bool operator()(int a, int b) const {
        if (abs(a) != abs(b)) return abs(a) > abs(b);   // 1차: 절댓값이 작은 것이 top
        return a > b;                                   // 2차: 같으면 작은 값(음수)이 top
    }
};

// 3. 직접 만든 구조체: 데이터 struct와 비교 struct를 따로
//    - struct는 멤버가 기본 public (class와 차이는 이것뿐) → public: 불필요
//      class로 쓰고 public:을 빠뜨리면 operator()가 private → 컴파일 에러
//    - 주의: operator()를 Human "안"에 넣고 priority_queue<Human>만 쓰면,
//      기본 비교자 less<Human>은 여전히 operator<를 찾음 → no match for 'operator<' 컴파일 에러
//      → operator()는 비교용 struct에 두고, 그 struct를 세 번째 인자로 넘긴다
struct Human {
    int weight, height;
    Human(int w, int h) : weight(w), height(h) {}
};

struct cmpWeight {
    bool operator()(const Human& a, const Human& b) const {
        return a.weight > b.weight;   // a가 무거우면 아래 → 가벼운 사람이 top
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // 1. 기본은 최대 힙, 최소 힙은 greater — BJ 11279, 1927
    //    - priority_queue<int> = priority_queue<int, vector<int>, less<int>> → 큰 값이 top
    //    - 세 번째 인자(비교 기준)만 바꾸고 싶어도, 두 번째(vector<int>)는 생략할 수 없음
    //    - sort와 반대로 보이는 이유: 같은 기준으로 sort했을 때 "맨 뒤"에 오는 원소가 top
    //      less → sort는 오름차순(맨 뒤 = 최댓값) → pq는 최대 힙
    //    - 11279와 1927은 이 선언 한 줄만 다름
    priority_queue<int> maxPq;
    priority_queue<int, vector<int>, greater<int>> minPq;
    for (int x : {4, 2, 10, 8, 6}) { maxPq.push(x); minPq.push(x); }
    cout << maxPq.top() << ' ' << minPq.top() << '\n';          // 10 2

    //    - 빈 pq에서 top(), pop()은 정의되지 않은 동작 (stack, queue와 같음)
    //      세 문제 모두 "비어 있으면 0 출력" → empty()부터 확인
    //    - cout 안의 삼항 연산자는 전체를 괄호로 (<<가 ?:보다 우선순위가 높음)
    priority_queue<int> emptyPq;
    cout << (emptyPq.empty() ? 0 : emptyPq.top()) << '\n';      // 0

    // 2. 절댓값 힙 — BJ 11286
    priority_queue<int, vector<int>, cmpAbs> absPq;             // 세 번째 인자엔 타입 이름만 (cmpAbs() X)
    for (int x : {3, -1, 1, -3, 2}) absPq.push(x);
    while (!absPq.empty()) {
        cout << absPq.top() << ' ';                             // -1 1 2 -3 3
        absPq.pop();
    }
    cout << '\n';

    // 3. 구조체 + 비교 struct
    priority_queue<Human, vector<Human>, cmpWeight> humanPq;
    humanPq.push(Human(60, 170));
    humanPq.push(Human(80, 160));
    humanPq.push(Human(50, 190));
    humanPq.push(Human(70, 175));
    while (!humanPq.empty()) {
        cout << humanPq.top().weight << ' ';                    // 50 60 70 80
        humanPq.pop();
    }
    cout << '\n';

    return 0;
}
