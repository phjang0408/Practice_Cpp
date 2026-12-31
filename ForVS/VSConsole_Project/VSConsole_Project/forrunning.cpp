#include <bits/stdc++.h>
using namespace std;

void print(vector<int> v) {
    for (int x : v) {
        cout << x << " ";
    }
    cout << '\n';
    return;
}

int n = 5, k = 3, a[5] = { 1,2,3,4,5 };

void combi(int start, vector<int> b) {
    if (b.size() == k) {
        print(b);
        return;
    }

    for (int i = start + 1; i < n; i++) {
        b.push_back(i);
        combi(i, b);
        b.pop_back();
    }

}

int main()
{
    vector<int> b;  // idx 그룹들이지.
    combi(-1, b);
    
    return 0;
}