// [자료구조 복습] 04. queue · deque — 단계 마무리 정리
// 푼 문제: BJ 2164 카드2, BJ 10866 덱, BJ 1021 회전하는 큐
// queue 기본 사용법: ../../01_DOIT/CHAPTER12_2/4_컨테이너어댑터_큐.cpp
// deque 기본 사용법: ../../01_DOIT/CHAPTER12/8_순차컨테이너_덱.cpp
// 자세한 기록: ../메모장.md
//
// 시간복잡도 (N = 원소 개수)
//   push / pop (queue: 뒤에 넣고 앞에서 빼기, deque: 양쪽 모두)   O(1)
//   front, back, empty, size                                      O(1)
//   deque의 dq[i], dq.at(i)                                        O(1)
//   값으로 위치 찾기 (처음부터 훑기)                               O(N)
//   큐 전체 출력 (복사본을 pop하며)                                O(N)

#include <iostream>
#include <queue>
#include <deque>
using namespace std;

// 큐 전체 출력 (디버깅용)
// 일부러 "값"으로 받음 → 함수 안의 q는 복사본이라 pop해도 원본은 그대로
// (const queue<int>&로 받으면 pop()을 못 하고, queue<int>&로 받으면 원본이 비워짐)
void printQueue(queue<int> q) {
    while (!q.empty()) {
        cout << q.front() << ' ';   // 맨 앞 보기
        q.pop();                    // 꺼내야 다음 원소가 front로 옴
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // 1. queue는 순회할 수 없다 — BJ 2164 (큐 내용을 예시로 출력해 보다가 발견)
    //    - queue에는 반복자(begin / end)가 없음 → for (int x : q)는 컴파일 에러, q[i]도 없음
    //      앞에서 꺼내고 뒤에 넣는 것만 허용하는 컨테이너 어댑터라서 그럼 (stack도 같음)
    //    - 볼 수 있는 건 front()(맨 앞), back()(맨 뒤) 두 개뿐
    //    - front()는 "보기만" 하고 꺼내지 않음 → pop() 없이 반복하면 같은 값만 계속 나옴
    //      while (!q.empty()) cout << q.front() << ' ';   // X: q가 줄지 않으니 empty()가 계속 false → 무한 출력
    //    - 전체를 보려면 front() 출력 + pop()을 반복해야 함 → 그런데 원본을 pop하면 큐가 비워짐
    //      → 복사본으로 출력하기 (위의 printQueue처럼 값으로 받는 함수)
    //    - 순회나 인덱스 접근이 꼭 필요하면 queue 대신 deque (2번)
    queue<int> Cards;
    for (int i = 1; i <= 4; i++) Cards.push(i);

    printQueue(Cards);                              // 1 2 3 4
    cout << "원본 크기: " << Cards.size() << '\n';  // 4 (그대로)

    // 2. deque는 인덱스 접근 가능 → 위치(idx)를 찾고, 회전 방향 고르기 — BJ 1021
    //    - deque는 dq[i], dq.at(i), 반복자(begin / end) 모두 있음 (queue와 다른 점)
    //      dq[i]는 범위 검사 X, dq.at(i)는 범위 검사 O (벗어나면 out_of_range 예외) — string, vector와 같음
    //      STL로 위치 찾기: find(dq.begin(), dq.end(), x) - dq.begin()  (<algorithm>, max_element와 같은 방식)
    //    - 2번(왼쪽 회전)은 idx번, 3번(오른쪽 회전)은 size - idx번 필요 → 적은 쪽 선택
    //      기준값 = 찾는 수의 위치 idx와 size / 2 의 비교 (1874의 "기준값부터 찾기"와 같은 방식)
    //    - size / 2는 정수 나눗셈이라 내림 → idx <= size / 2 면 2번
    //      size 4(짝수), idx 2: 2번 2회 = 3번 2회 → 어느 쪽이든 같음
    //      size 5(홀수), idx 2(가운데): 2번 2회 < 3번 3회 → 가운데는 2번이 더 빠름
    //      → < 가 아니라 <= 로 써야 가운데를 2번 쪽에 넣어서 손해가 없음
    //    - 처음에 틀린 것: 덱에 수를 안 넣고 x와 비교하며, 원소 번호를 vector로 따로 적으려 함
    //      회전할 때마다 모든 원소의 위치가 바뀌어서, 번호를 따로 들고 있으면 매번 같이 고쳐야 함
    //      → 실제 수(1 ~ N)를 덱에 넣고 그대로 돌리면, 위치는 덱이 알아서 관리 (시뮬레이션은 상태를 그대로 담기)
    deque<int> Deq;
    for (int i = 1; i <= 5; i++) Deq.push_back(i);     // 1 2 3 4 5 (홀수 개)

    int x = 3;                                          // 가운데 수를 뽑고 싶음
    int idx = -1;                                       // 아직 못 찾음 (0은 맨 앞이라 "못 찾음"과 구분 안 됨)
    for (int i = 0; i < (int)Deq.size(); i++) {
        if (Deq.at(i) == x) { idx = i; break; }         // 인덱스 접근으로 위치 찾기 O(N)
    }
    cout << "idx: " << idx << ", 2번: " << idx << "회, 3번: " << (int)Deq.size() - idx << "회\n";   // idx: 2, 2번: 2회, 3번: 3회
    cout << (idx <= (int)Deq.size() / 2 ? "2번 선택" : "3번 선택") << '\n';                         // 2번 선택

    while (Deq.front() != x) {                          // 2번 연산: 맨 앞을 맨 뒤로
        int ToMove = Deq.front();
        Deq.pop_front();
        Deq.push_back(ToMove);
    }
    for (int v : Deq) cout << v << ' ';                 // 3 4 5 1 2 (deque는 범위 기반 for 가능)
    cout << '\n';

    return 0;
}
