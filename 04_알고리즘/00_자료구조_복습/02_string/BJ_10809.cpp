#include <iostream>
#include <string>

using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    string s;
    cin >> s;

    for(char ch = 'a'; ch <= 'z'; ch++){
        size_t idx = s.find(ch);
        if(idx != string::npos){
            cout << idx << ' ';
        }
        else{
            cout << -1 << ' ';
        }
    }

    return 0;
}
