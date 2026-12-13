#include <iostream>
#include <stack>
#include <string>

using namespace std;

int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	
	int n;
	string s;
	stack<char> V_L, V_R;

	cin >> n;
	for(int i = 0;i<n;i++){
		cin>>s;
		for(char ch : s){
			if(ch == '('){
				V_L.push(ch);
			}
			else if(ch == ')'){
				V_L.pop();
			}
		}

	}


	return 0;
}