// [자료구조 복습] 09. 종합 (어떤 자료구조를 쓸지 고르기) — 단계 마무리 정리
// 푼 문제: BJ 1406 에디터, BJ 5397 키로거, BJ 2346 풍선 터뜨리기
// 자세한 기록: ../메모장.md
//
// 시간복잡도
//   string 중간 insert / erase             O(N)       (뒤의 글자를 전부 밀거나 당김)
//   stack 2개: 커서 이동, 삽입, 삭제       O(1)
//   1406 전체                              O(N + M)   (N = 초기 글자 수, M = 명령 수)
//   5397 전체                              O(L)       (L = 키 기록 길이)
//   2346 전체                              O(이동 횟수의 합)   (deque 회전 한 칸은 O(1))

#include <iostream>
#include <string>
#include <stack>
#include <deque>
using namespace std;

// 1. 커서 문제 → 스택 2개 — BJ 1406, 5397
//    - 떠올리는 기준: 기준점(커서)이 한 칸씩 움직이고, 변화가 항상 기준점 바로 옆에서만 일어남
//    - Left.top() = 커서 바로 왼쪽 글자, Right.top() = 커서 바로 오른쪽 글자
//    - 바깥 if는 "어떤 명령인가", 안쪽 if는 "실행할 수 있는가"로 나누기
//      if (ch == '<' && !Left.empty())로 묶으면, 스택이 비었을 때 '<'가 else까지 내려가 글자로 push됨
string typeKeys(const string& keys) {
    stack<char> Left, Right;                // 함수 안에 선언 → 테스트 케이스마다 새 스택
    for (char ch : keys) {
        if (ch == '<') {
            if (Left.empty()) continue;
            Right.push(Left.top());
            Left.pop();
        }
        else if (ch == '>') {
            if (Right.empty()) continue;
            Left.push(Right.top());
            Right.pop();
        }
        else if (ch == '-') {
            if (Left.empty()) continue;
            Left.pop();
        }
        else Left.push(ch);
    }

    // Left는 top부터 꺼내면 거꾸로 → 전부 Right로 옮긴 뒤 꺼내면 원래 순서
    while (!Left.empty()) {
        Right.push(Left.top());
        Left.pop();
    }
    string result;
    while (!Right.empty()) {
        result += Right.top();
        Right.pop();
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cout << typeKeys("<<BP<A>>Cd-") << '\n';        // BAPC (맨 앞에서 누른 '<'는 무시)

    // 2. 원형으로 돌면서 하나씩 제거 → deque 회전, 번호는 pair로 같이 묶기 — BJ 2346
    //    - {이동할 칸 수, 풍선 번호}를 묶으면 회전해도 번호가 값을 따라다님 (1021에서 꼬였던 부분)
    //    - 터뜨리는 순간 오른쪽 풍선이 맨 앞에 옴 → 오른쪽은 move - 1번, 왼쪽은 |move|번 회전
    //    - pop한 직후 비었는지 확인 → 빈 deque에서 front() / back()은 정의되지 않은 동작
    deque<pair<int, int>> balloons;
    int number = 1;
    for (int x : {3, 2, 1, -3, -1}) balloons.push_back({x, number++});

    while (!balloons.empty()) {
        int move = balloons.front().first;
        cout << balloons.front().second << ' ';     // 1 4 5 3 2
        balloons.pop_front();
        if (balloons.empty()) break;                // 마지막 풍선이면 이동할 필요 없음

        if (move > 0) {
            for (int i = 0; i < move - 1; i++) {    // 맨 앞을 맨 뒤로
                balloons.push_back(balloons.front());
                balloons.pop_front();
            }
        }
        else {
            for (int i = 0; i < -move; i++) {       // 맨 뒤를 맨 앞으로
                balloons.push_front(balloons.back());
                balloons.pop_back();
            }
        }
    }
    cout << '\n';

    return 0;
}
