#include <iostream>
#include <string>

constexpr int M = 1234567891;

using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int L;
    long long hash = 0, p = 1;
    cin >> L;

    char ch;
    for(int i=0;i<L;i++){
        cin >> ch;

        long long x = (ch-'a'+1) * p;
        p *= 31;
        p %= M;

        hash += x;
        hash %= M;

    }

    cout << hash;

    return 0;
}
