#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef pair<int,int> pii;
// 매개변수 타입은, 벡터에 들어있는 원소타입
bool compare(pii a, pii b){
    if(a.second != b.second){
        return a.second < b.second;
    }
    else{
        return a.first < b.first;
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, a, b;
    vector<pii> v;

    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cin >> a >> b;
        v.push_back(make_pair(a, b));
    }

    sort(v.begin(),v.end(),compare);

    for(int i=0; i < v.size(); i++){
        cout<< v[i].first << " " << v[i].second << '\n';
    }
    return 0;
}