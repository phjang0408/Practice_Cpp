#include <bits/stdc++.h>
// split
using namespace std;

void print(vector<int> v) {
    for (int x : v) {
        cout << x << " ";
    }
    cout << '\n';
    return;
}

vector<string> split(const string& str, const string& delimiter) {
    vector<string> result;
    auto start = 0;
    auto end = str.find(delimiter);
    while (end != string::npos) {
        result.push_back(str.substr(start, end - start));
        start = end + delimiter.size();
        end = str.find(delimiter, start);
    }
    result.push_back(str.substr(start));

    return result;

}

int main()
{
    string s = "apple,banana,grape,mellon";
    vector<string> fruits = split(s, ",");
    for(string fruit : fruits){
        cout << fruit << " ";
    }

    
    return 0;
}