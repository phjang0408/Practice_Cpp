#include <bits/stdc++.h>
using namespace std;

// 1. 재귀함수 버전 - 패턴 암기!

int n = 5, k = 3, a[5] = { 1,2,3,4,5 };

void print(vector<int> v) {
    for (int i : v)  cout << i << " ";
    cout << "\n";
    return;
}

void combi(int start, vector<int>& b) {
    if (b.size() == k) {    // 2. 기저사례 : k개 뽑았다면 종료
        // logic이 들어감, 여기선 print
        print(b);
        return;
    }
    // 3. b는 a 배열에서 "뽑을 요소들의 index"들이다. 
    // -> index 기반으로 선정해야, 값 중복 문제 해결

    // i가 start + 1이기에, 뒤에 들어가는 수는 무조건 앞보다 큼
    for (int i = start + 1; i < n; i++) {   
        b.push_back(i);
        combi(i, b);
        b.pop_back();
    }
    return;
}

int main()
{
    vector<int> b;  // 1. 빈 벡터 b를 채워가면서 중간중간 찍는 느낌.
    combi(-1, b);
    return 0;
}

// 순열은 <algorithm>에 구현이 되어 있지만, 조합은 없다.
// 따라서 직접 만들고, 1. 재귀버전 과 2. 중첩 for 버전이 두 개 있다.
// 여기서 "3개 이하"를 뽑으면 [중첩 for], "4개 이상"이면 [재귀함수] 버전이 좋다.

/*  ----> [b 안에서 뒤로 갈 수록 점점 큰 수들을 뽑아가면 조합이 된다.]
    0 1 2   0 2 3   0 3 4   1 2 3   1 3 4   2 3 4
    0 1 3   0 2 4           1 2 4   
    0 1 4

*/