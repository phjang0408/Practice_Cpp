#include <bits/stdc++.h>

using namespace std;

void print(vector<int> v) {
    for (int x : v) {
        cout << x << " ";
    }
    cout << '\n';
    return;
}


int main()
{
    map<int, int> mp_ii;
    vector<int> v = { 1,1,2,2,3,3 };
    for (int i : v) {
        mp_ii[i] = 1;   // 조회 및 생성
    }

    vector<int> ret;
    for (auto i : mp_ii) {
        ret.push_back(i.first);
    }
    print(ret);
    
    return 0;
}