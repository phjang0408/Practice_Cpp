#include <iostream>
#include <stack>
#include <string>

using namespace std;

int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	
	int n;
	string s;

	cin >> n;
	for(int i = 0;i<n;i++){
		stack<char> st;
		cin>>s;
		bool isVPS = true;
		for(char ch : s){
			if(ch == '('){
				st.push(ch);
			}
			else if(ch == ')'){
				if(st.empty()){
					isVPS = false;
					break;
				}
				st.pop();
			}
		}
		if(isVPS == true && st.empty()){
			cout << "YES\n";
		}
		else{
			cout << "NO\n";
		}
	}


	return 0;
}