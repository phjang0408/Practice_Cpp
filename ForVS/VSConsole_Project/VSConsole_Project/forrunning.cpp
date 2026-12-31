#include <bits/stdc++.h>
using namespace std;

// 2. 중첩 for문
// 중첩 for문도 재귀함수 버전과 구성 원리는 똑같다.
// k개를 뽑는다면, for문도 k개가 필요하다.
int main()
{
    
    int n = 5;  // 5C3을 구한다면 -> for문은 3개

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                cout << i << " : " << j << " : " << k <<'\n';
            }
        }
    }

    cout << "=====================\n";

    // 다른 버전, for문 안에만 다를 뿐이다.
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            for (int k = 0; k < j; k++) {
                cout << i << " : " << j << " : " << k << '\n';
            }
        }
    }
    return 0;
}