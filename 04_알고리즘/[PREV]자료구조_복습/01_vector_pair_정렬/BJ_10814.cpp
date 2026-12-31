#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

typedef pair<int,string> pis;

bool compare(pis p1, pis p2){
    if(p1.first != p2.first){
        return p1.first < p2.first;
    }
    return false;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, age;
    string name;
    vector<pis> vec;

    cin >> n;
    
    for (int i = 0; i < n; i++)
    {
        cin >> age >> name;
        vec.push_back(make_pair(age,name));
    }

    stable_sort(vec.begin(),vec.end(),compare);

    for(int i = 0;i < n;i++){
        cout <<vec[i].first << " " << vec[i].second << '\n';
    }
    return 0;
}