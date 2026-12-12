// [자료구조 복습] 02. string — 단계 마무리 정리
// 푼 문제: BJ 10809 알파벳 찾기, BJ 15829 Hashing(서브), BJ 1157 단어 공부, BJ 1316 그룹 단어 체커
// string 기본 함수: ../../01_DOIT/CHAPTER11/[총정리]string.cpp
// 자세한 기록: ../메모장.md
//
// 시간복잡도 (N = 문자열 길이)
//   s[i], s.at(i)          O(1)
//   s.find(c)              O(N)
//   빈도 배열 세기          O(N)   (한 번 훑기)
//   빈도 배열 최댓값 찾기    O(26)

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

constexpr int MOD = 1234567891;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // 1. size_t와 npos — BJ 10809
    //    - size_t: 부호 없는 정수 (음수 없음). size(), length(), find()의 반환 타입
    //    - npos: size_t의 가장 큰 값 → find가 못 찾으면 반환
    //    - 빈 문자열에서 s.size() - 1 → -1이 아니라 엄청 큰 수! (i < s.size()로 쓰기)
    string s = "baekjoon";
    size_t idx = s.find('k');                       // auto idx = ... 도 가능
    if (idx != string::npos) cout << "k 위치: " << idx << '\n';
    if (s.find('z') == string::npos) cout << "z 없음\n";

    // 2. string을 char 배열처럼 다루기 — BJ 10809
    //    s[i]    : 범위 검사 X (빠름)       → vector의 []도 마찬가지
    //    s.at(i) : 범위 검사 O (out_of_range 예외) → 원인 모를 버그는 .at()으로 바꿔 확인
    string t = "abc";
    for (char c : t) cout << c;                     // 복사해서 읽기만
    cout << '\n';
    for (char& c : t) c = toupper(c);               // 참조로 받아야 원본 수정
    cout << "대문자로: " << t << '\n';

    // 3. 문자 ↔ 인덱스 (char는 아스키 코드 = 정수) — BJ 1157
    //    'a'~'z' → 0~25 : c - 'a'     ('a' 대신 97 같은 숫자 쓰지 않기)
    //    0~25 → 'A'~'Z' : 'A' + i     (char에 int 대입 OK, 넣는 값이 아스키 코드로 맞는지가 중요)
    //    '0'~'9' → 0~9  : c - '0'
    cout << "'c' - 'a' = " << ('c' - 'a') << ", 'A' + 2 = " << char('A' + 2) << '\n';

    // 4. 빈도 배열 + 대소문자 합치기 + 최댓값 위치 — BJ 1157
    //    tolower로 맞춘 "그 변수"를 끝까지 써야 함 (ch로 계산하면 'Z' - 'a' = -7 → 배열 밖)
    //    범위 기반 for는 값만 → 위치가 필요하면 인덱스 for
    //    max_count에는 개수를, 시작값은 0 / 동점이면 '?'
    string word = "zZa";
    vector<int> cnt(26, 0);
    for (char ch : word) {
        char low = tolower(ch);
        if (low >= 'a' && low <= 'z') cnt[low - 'a']++;
    }
    int maxCount = 0;
    char answer = '?';
    for (int i = 0; i < 26; i++) {
        if (cnt[i] == maxCount) answer = '?';
        else if (cnt[i] > maxCount) { maxCount = cnt[i]; answer = 'A' + i; }
    }
    cout << "가장 많은 알파벳: " << answer << '\n';
    //    STL: max_element(...) - begin() = 최댓값의 인덱스 (동점은 count로 따로 확인)
    int maxIdx = max_element(cnt.begin(), cnt.end()) - cnt.begin();
    cout << "max_element 인덱스: " << maxIdx << " (" << char('A' + maxIdx) << ")\n";

    // 5. 모듈러 연산 — BJ 15829
    //    (a + b) % M = ((a % M) + (b % M)) % M,  (a × b) % M = ((a % M) × (b % M)) % M
    //    - 다 계산한 뒤가 아니라 "매 단계" % M (곱셈·덧셈 모두)
    //    - % 하기 전 값(약 12억 × 31)까지 담도록 long long (받는 변수, 반환 타입까지)
    //    - 거듭제곱은 pow(double) 대신 직접: 이전 값에 한 번만 더 곱하기 → O(L)
    //    - "~로 나눈 나머지를 출력" (1,000,000,007 등) → long long + 매 단계 % M
    string h = "abcde";
    long long hashValue = 0, p = 1;                 // p = 31^i
    for (char c : h) {
        hashValue = (hashValue + (c - 'a' + 1) * p) % MOD;
        p = p * 31 % MOD;
    }
    cout << "해시값: " << hashValue << '\n';       // 4739715

    // 6. 연속 덩어리 검사 (그룹 단어) — BJ 1316
    //    "전에 본 적 있음(seen 배열)" + "바로 앞 글자와 다름" → 그룹 단어 아님
    //    반복문이 겹치면 안쪽 변수는 j로 (바깥 i를 가리지 않게)
    vector<string> words = {"happy", "aabbbccb", "ccazzzzbb"};
    for (const string& w : words) {
        bool seen[26] = {false};
        bool isGroup = true;
        for (size_t j = 0; j < w.size(); j++) {
            if (j > 0 && w[j] == w[j - 1]) continue;    // 연속이면 통과
            if (seen[w[j] - 'a']) { isGroup = false; break; }
            seen[w[j] - 'a'] = true;
        }
        cout << w << ": " << (isGroup ? "그룹 단어" : "아님") << '\n';
    }

    return 0;
}
