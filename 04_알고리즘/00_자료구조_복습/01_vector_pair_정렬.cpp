// [자료구조 복습] 01. vector · pair · 정렬 — 단계 마무리 정리
// 푼 문제: BJ 11650 좌표 정렬하기, BJ 11651 좌표 정렬하기 2, BJ 1181 단어 정렬, BJ 10814 나이순 정렬
// 자세한 기록: ../메모장.md
//
// 비교 함수 compare(a, b) = "a가 b보다 앞에 와야 하나?"
//   true → a가 앞 / false → 앞에 올 필요 없음 (같은 순위도 false, <= 금지)
//   stable_sort: 같은 순위면 입력 순서 유지 (BJ 10814)
//
// 시간복잡도
//   sort            O(N log N)
//   stable_sort     O(N log N)
//   unique + erase  O(N)
//   push_back       평균 O(1)

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// 1. typedef로 긴 타입 줄이기 (코테 관례: pii, ll, vi)
//    한 글자 이름(p)은 변수 이름과 겹치기 쉬우니 피하기
typedef pair<int, int> pii;     // using pii = pair<int, int>; 와 같음

// 2. 비교 함수
//    - sort가 원소 두 개를 꺼내 compare(a, b)를 알아서 여러 번 호출함
//    - 매개변수 타입 = 벡터의 원소 타입 (const &로 받으면 복사 없음)
//    - true를 반환하면 a가 b보다 앞에 옴 → a < b 반환 = 오름차순
//    - 직접 만들면 정렬 기준을 "전부" 써야 함 (sort는 같은 값끼리 순서를 안 지켜 줌)
bool cmpBySecond(const pii& a, const pii& b) {      // BJ 11651
    if (a.second != b.second) return a.second < b.second;   // 1차: second
    return a.first < b.first;                                // 2차: first
}

bool cmpByLength(const string& a, const string& b) { // BJ 1181
    if (a.length() != b.length()) return a.length() < b.length();  // 1차: 길이
    return a < b;                                                    // 2차: 사전순 (문자열도 < 로 비교)
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // 3. pair: 두 값을 한 묶음으로, .first / .second로 접근
    vector<pii> pts = {{3, 4}, {1, 1}, {1, -1}, {2, 2}, {3, 3}};
    pts.push_back(make_pair(0, 4));     // 또는 pts.push_back({0, 4});

    // 4. pair 기본 정렬: first 먼저, 같으면 second (비교 함수 필요 없음) — BJ 11650
    sort(pts.begin(), pts.end());
    cout << "first 기준: ";
    for (auto& q : pts) cout << "(" << q.first << "," << q.second << ") ";
    cout << '\n';

    // 5. second 기준: 비교 함수를 세 번째 인자로 (이름만 넘김, 호출 X) — BJ 11651
    sort(pts.begin(), pts.end(), cmpBySecond);
    cout << "second 기준: ";
    for (auto& q : pts) cout << "(" << q.first << "," << q.second << ") ";
    cout << '\n';

    // 6. 정렬 + unique + erase로 중복 제거 — BJ 1181
    //    unique는 "붙어 있는" 중복만 앞으로 정리하고 쓰레기 구간 시작 위치를 반환
    //    → 반드시 정렬 먼저, 그다음 erase로 실제 삭제
    vector<string> words = {"but", "no", "i", "more", "no", "it", "more"};
    sort(words.begin(), words.end(), cmpByLength);
    words.erase(unique(words.begin(), words.end()), words.end());
    cout << "단어 정렬: ";
    for (auto& w : words) cout << w << ' ';
    cout << '\n';

    return 0;
}
