// [자료구조 복습] 07. map — 단계 마무리 정리
// 푼 문제: BJ 1620 나는야 포켓몬 마스터 이다솜
// 개념 정리: Notion [C++] 자료구조 / 07_map
// 자세한 기록: ../메모장.md
//
// 시간복잡도 (N = 원소 개수)
//   insert, [], find, count, erase(키)   O(log N)   (set과 같은 균형 이진 탐색 트리)
//   값으로 키 찾기                       O(N)       (값은 정렬 기준이 아니라 하나씩 다 확인)
//   1620 전체                            저장 O(N log N) + 문제 M개 O(M log N)

#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <cctype>   // isdigit
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // 1. 넣기: []는 덮어쓰고, insert는 이미 있는 키면 무시
    map<string, int> m;
    m["Tom"] = 30;
    m["Tom"] = 50;
    m.insert({"Tom", 70});
    cout << m["Tom"] << '\n';                                   // 50

    // 2. 찾기: []는 없는 키를 만들어 버림 → 확인은 count, 값까지 쓰려면 find
    if (m.count("Bob") == 0) cout << "없음 " << m.size() << '\n';   // 없음 1
    if (m["Bob"] == 0) cout << "생김 " << m.size() << '\n';         // 생김 2 (확인만 했는데 추가됨)
    auto it = m.find("Tom");
    if (it != m.end()) cout << it->first << ' ' << it->second << '\n';   // Tom 50

    // 3. 개수 세기: 없으면 0으로 만든 뒤 ++ → 처음 나온 단어는 1
    map<string, int> cnt;
    for (const char* w : {"apple", "banana", "apple"}) cnt[w]++;
    for (const auto& p : cnt) cout << p.first << ' ' << p.second << ' ';   // apple 2 banana 1
    cout << '\n';

    // 4. 양방향으로 찾기: 같은 데이터를 두 번 저장 — BJ 1620
    //    - 번호 → 이름: vector O(1), map O(N)  /  이름 → 번호: vector O(N), map O(log N)
    //      → 둘 다 만들어서 각자 빠른 쪽만 쓴다 (메모리를 더 써서 시간을 줄임)
    //    - map도 set처럼 사전순으로 정렬됨 → 들어온 순서는 second에 저장한 번호에만 남아 있음
    //      next(dic_map.begin(), k)는 "k번 포켓몬"이 아니라 "사전순으로 k칸 뒤"
    //    - set은 번호를 저장할 곳이 없어서 탈락
    map<string, int> dic_map;
    vector<string> dic_vec;
    int num = 1;                                                // 포켓몬 번호는 1부터
    for (const char* name : {"Bulbasaur", "Ivysaur", "Venusaur", "Charmander"}) {
        dic_map.insert({name, num++});
        dic_vec.push_back(name);                                // 번호순으로 들어오므로 정렬 불필요
    }

    //    - 숫자인지 문자열인지: string으로 받고 첫 글자만 isdigit → 숫자일 때만 stoi
    for (string q : {"2", "Charmander"}) {
        if (isdigit(q[0])) cout << dic_vec[stoi(q) - 1] << '\n';    // Ivysaur (인덱스는 0부터라 -1)
        else cout << dic_map.find(q)->second << '\n';               // 4
    }

    return 0;
}
