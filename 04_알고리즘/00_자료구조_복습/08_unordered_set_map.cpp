// [자료구조 복습] 08. unordered_set · unordered_map — 단계 마무리 정리
// 푼 문제: BJ 1764 듣보잡, BJ 10816 숫자 카드 2
// 개념 정리: Notion [C++] 자료구조 / 08_unordered_map_set
// 자세한 기록: ../메모장.md
//
// 시간복잡도 (N = 원소 개수)
//   insert, [], find, count, erase(키)   평균 O(1), 최악 O(N)   (해시 테이블, 충돌이 몰리면 최악)
//   값으로 키 찾기                       O(N)                   (map과 같음)
//   1764 전체                            저장 O(N) + 확인 O(M) + 결과 K개 정렬 O(K log K)
//   10816 전체                           저장 O(N) + 조회 O(M)  (map이면 O((N + M) log N))

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <unordered_set>
#include <unordered_map>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // 1. 있다/없다만 필요 → unordered_set, 결과의 순서는 따로 정렬 — BJ 1764
    //    - 명단은 "있나?"만 물어보고 순회하지 않음 → 정렬되어 있을 필요 없음
    //    - 찾자마자 출력하면 두 번째 명단 순서대로 나옴 → 모아서 마지막에 sort 한 번
    unordered_set<string> notHeard = {"tom", "alice", "bob"};
    vector<string> both;
    for (const char* name : {"tom", "clinton", "alice"}) {
        if (notHeard.find(name) != notHeard.end()) both.push_back(name);
    }
    sort(both.begin(), both.end());
    cout << both.size() << '\n';                                // 2
    for (const string& name : both) cout << name << ' ';        // alice tom
    cout << '\n';

    // 2. 딸린 정보(개수)까지 필요 → unordered_map — BJ 10816
    //    - 저장은 []++ (없으면 0으로 만든 뒤 ++), 조회는 find (없는 키를 만들지 않음)
    unordered_map<int, int> cards;
    for (int x : {6, 3, 2, 10, 10, 10, -10, -10, 7, 3}) cards[x]++;
    for (int x : {10, 9, -5, 2, 3, 4, 5, -10}) {
        auto it = cards.find(x);
        cout << (it != cards.end() ? it->second : 0) << ' ';    // 3 0 0 1 2 0 0 2
    }
    cout << '\n';

    // 3. 같은 문제를 빈도 배열로: 음수는 OFFSET을 더해 0번부터 시작하게 밀기 (c - 'a'와 같은 방법)
    //    - 범위가 -1000만 ~ 1000만이면 int 2000만 개 = 약 80MB
    const int OFFSET = 10;                                      // 예시라서 범위를 -10 ~ 10으로 줄임
    vector<int> cnt(2 * OFFSET + 1);
    for (int x : {10, 10, -10}) cnt[x + OFFSET]++;
    cout << cnt[10 + OFFSET] << ' ' << cnt[-10 + OFFSET] << '\n';   // 2 1

    return 0;
}
