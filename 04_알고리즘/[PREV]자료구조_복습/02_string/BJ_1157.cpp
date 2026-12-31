#include <iostream>
#include <string>
#include <vector>
#include <algorithm>


using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    string s;
    vector<int> count_ch(26,0);
    int max_count = 0;
    char max_char = '?';

    cin >> s;
    for(char ch : s){
        int idx;
        char lowch = tolower(ch);
        if(lowch >= 'a' && lowch <= 'z'){
            idx = lowch-'a';
            count_ch[idx]++;
        }
    }

    for(int i = 0; i< count_ch.size(); i++){
        if(count_ch[i] == max_count){
            max_char = '?';
        }
        else if(count_ch[i] > max_count){
            max_count = count_ch[i];
            max_char = i + 'A';
        }
    }
    cout << max_char;

    return 0;
}