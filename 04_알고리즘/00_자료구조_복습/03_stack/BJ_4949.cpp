#include <iostream>
#include <string>
#include <stack>

using namespace std;

bool isBalanced(const string& str) {
	stack<char> Par;
	for (char ch : str) {
		// 여는 괄호
		if (ch == '[' || ch == '(')	Par.push(ch);	// ||로 같이 push

		// 닫는 괄호
		else if (ch == ']' || ch == ')') {
			// 여는 괄호를 대소에 따라 '기대값'을 설정
			char expected = (ch == ']') ? '[' : '(';

			// || 연산자는 앞이 참이면, 뒤는 실행하지 않음. => "단락 평가"
			if (Par.empty() || Par.top() != expected) {
				return false;
			}

			Par.pop();
		}
	}

	// 마지막 return에 empty 검사로 반환
	return Par.empty();
}

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	string str;
	while (getline(cin, str)) {
		if (str == ".")	break;	// .을 받고, ignore 대신에 한 줄 받고, .만 있으면 종료

		cout << (isBalanced(str)) ? "yes\n" : "no\n";
	}

	return 0;
}

/*
1. 중목되는 조건문은 통합하기 : 대소괄호 여는 곳
2. 조기반환 : || 연산자는 앞이 참이면, 뒤는 실행하지 않음.
3. 경우통합 : 닫는 대소괄호를 따로 변수로 두어, '기댓값'을 설정하는 패턴
4. 함수로 분리 : isBalanced() 함수로 분리 -> cout 안에서 삼항연산자
	return에서도 empty() 검사로 반환
*/