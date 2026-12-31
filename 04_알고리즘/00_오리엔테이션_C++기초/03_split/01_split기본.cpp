#include <bits/stdc++.h>
using namespace std;

vector<string> split(const string& input, string delimiter) {
    vector<string> result;              // 저장할 컨테이너

    auto start = 0;                     // str.begin() X / int 값임
    auto end = input.find(delimiter, 0);   // 1. end = delimiter 위치, 처음 find는 앞에서 탐색

    while (end != string::npos) {
        result.push_back(input.substr(start, end-start)); // 2. 요소 생성 및 저장 / end - start가 단어 길이
        start = end + delimiter.size();                   // 3. start 업데이트
        end = input.find(delimiter, start);               // 1-1. "업뎃된 start"에서 구분자 찾기 시작
    }
    result.push_back(input.substr(start));   // 마지막 요소를 저장, end = npos라서 substr의 뒤는 뺌(상관은 없음)

    return result;
}

int main()
{
    string str = "apple,banana,orange,grape";
    vector<string> fruits = split(str, ",");

    for (const string& fruit : fruits) { 
        cout << fruit << " ";
    }
    cout << '\n';
    
    // 구분자가 2글자 이상 + 공백도 구분한다면
    string str2 = "old -> now -> future";
    vector<string> time = split(str2, " -> ");
    for (const string& word : time) {
        cout << word << " ";
    }
    return 0;
}