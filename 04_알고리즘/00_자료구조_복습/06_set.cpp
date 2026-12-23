// [자료구조 복습] 06. set — 단계 마무리 정리
// 푼 문제: BJ 7785 회사에 있는 사람, BJ 7662 이중 우선순위 큐
// 개념 정리: Notion [C++] 자료구조 / 06_set, [C++] / 10_반복자
// 자세한 기록: ../메모장.md
//
// 시간복잡도 (N = 원소 개수)
//   insert, erase(값), find, count   O(log N)   (균형 이진 탐색 트리: 매번 한쪽을 버림)
//   lower_bound, upper_bound         O(log N)   (멤버 함수일 때만, algorithm의 함수는 O(N))
//   begin, rbegin (최소, 최대)       O(1)
//   next, prev, advance, distance    O(움직인 칸 수)
//   연산 n번 (7785, 7662)            O(n log n)
//   multiset의 erase(값), count는 여기에 같은 값의 개수만큼 더 걸림

#include <iostream>
#include <set>
#include <string>
#include <iterator>     // prev, distance
#include <functional>   // greater
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // 1. vector 대신 set: 값으로 검색해서 지우는 일이 많을 때 — BJ 7785
    //    - vector: 끝에 넣기 O(1), 값으로 지우기 O(N) / set: 둘 다 O(log N)
    //    - 전체 시간 = 연산 1번의 시간복잡도 × 연산 횟수
    //    - 비교 기준은 두 번째 인자 (pq와 달리 내부 컨테이너 자리가 없음)
    //    - 방향은 sort와 같음: cmp(a, b)가 true면 a가 앞 (pq는 반대)
    //    - string은 a < b면 사전순 → 역순은 greater (ASCII 기준이라 대문자가 소문자보다 앞)
    set<string, greater<string>> names;
    for (const char* s : {"Baha", "Askar", "Artem"}) names.insert(s);
    names.erase("Baha");                                        // 없는 값이어도 그냥 넘어감
    for (const string& s : names) cout << s << ' ';             // Askar Artem
    cout << '\n';

    // 2. 최대·최소를 둘 다 지우고, 중복도 허용: multiset — BJ 7662
    //    - 한쪽만 필요하면 priority_queue, 양쪽 다 필요하면 set / multiset
    //    - set을 쓰면 같은 값이 사라져서 틀림
    //    - 반복자는 중위 순회(왼쪽 → 부모 → 오른쪽) → begin이 최소, rbegin이 최대
    multiset<int> ms = {5, 5, 5, 3, 9};
    cout << *ms.rbegin() << ' ' << *ms.begin() << '\n';         // 9 3

    //    - 최댓값 지우기: rbegin()은 역방향 반복자라 erase에 넣으면 컴파일 에러
    //      → end()는 순방향 반복자이므로, prev로 한 칸 앞(마지막 원소)을 넘긴다
    //    - 비어 있으면 prev(end()), erase(begin())은 정의되지 않은 동작 → empty()부터 확인
    if (!ms.empty()) ms.erase(prev(ms.end()));                  // 9 삭제
    if (!ms.empty()) ms.erase(ms.begin());                      // 3 삭제

    //    - erase(반복자)는 하나만, erase(값)은 같은 값을 전부 지움
    ms.erase(ms.find(5));
    cout << ms.size() << ' ';                                   // 2
    ms.erase(5);
    cout << ms.size() << '\n';                                  // 0

    // 3. 몇 번째 원소인지: it - s.begin()은 컴파일 에러 → distance (한 칸씩 세므로 O(N))
    set<int> s = {2, 4, 6, 8, 10};
    cout << distance(s.begin(), s.find(8)) << '\n';             // 3 (정렬된 순서에서 0부터)

    return 0;
}
