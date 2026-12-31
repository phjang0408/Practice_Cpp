// [자료구조 복습] 03. stack — 단계 마무리 정리
// 푼 문제: BJ 9012 괄호, BJ 4949 균형잡힌 세상, BJ 1874 스택 수열
// stack 기본 사용법: ../../01_DOIT/CHAPTER12_2/3_컨테이너어댑터_스택.cpp
// 자세한 기록: ../메모장.md
//
// 시간복잡도 (N = 문자열 길이)
//   push, pop, top, empty   O(1)
//   괄호 검사                O(N)   (한 글자씩 한 번 훑기)

#include <iostream>
#include <string>
#include <stack>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // 1. empty 확인 + top/pop 접근을 || 하나로 — BJ 9012, 4949
    //    - 닫는 괄호는 "가장 최근에 나온, 아직 짝 없는 여는 괄호"와 짝 → 가장 최근 것 = 스택
    //    - 스택은 케이스 반복문 "안"에 선언 → 케이스마다 새 스택 (밖에 두면 앞 케이스의 '('가 섞임)
    //    - 닫는 괄호에 맞는 여는 괄호를 기댓값(expected)으로 정해 두고 한 번만 비교
    //    - 실패 조건 두 개를 || 하나로: st.empty() || st.top() != expected
    //      A || B는 A가 참이면 B를 실행하지 않음 (단락 평가) → 비었으면 top()을 부르지 않음
    //      순서를 바꿔 top()을 먼저 쓰면 빈 스택에서 top() 호출 → 정의되지 않은 동작
    //    - 중간에 실패하면 플래그로 기억 + break → 끝나면 ok && st.empty() (남은 여는 괄호가 없어야 성공)
    vector<string> cases = {"([])", "())", "(]", "(("};
    for (const string& str : cases) {
        stack<char> st;                                 // 케이스마다 새 스택
        bool ok = true;
        for (char ch : str) {
            if (ch == '(' || ch == '[') st.push(ch);
            else if (ch == ')' || ch == ']') {
                char expected = (ch == ')') ? '(' : '[';
                if (st.empty() || st.top() != expected) { ok = false; break; }
                st.pop();
            }
        }
        cout << str << ": " << ((ok && st.empty()) ? "균형" : "불균형") << '\n';
    }

    // 2. cout 안의 삼항 연산자는 전체를 괄호로 — BJ 4949
    //    << 가 ?: 보다 우선순위가 높음
    //    cout << isOk ? "yes\n" : "no\n";      // X: (cout << isOk) ? ... 로 해석
    //                                          //    → 1 / 0만 줄바꿈 없이 출력되고 "yes" / "no"는 버려짐
    //    cout << (isOk ? "yes\n" : "no\n");    // O
    //    컴파일 경고 "second operand of conditional expression has no effect" = 삼항 연산자 결과가 버려지고 있다는 신호
    bool isOk = true;
    cout << (isOk ? "yes\n" : "no\n");

    return 0;
}
