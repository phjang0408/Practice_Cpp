#include <iostream>
#include <tuple>		// 0. <tuple> 헤더를 사용한다.
#include <string>
/*
	튜플 : '다른 종류의 데이터 형식을 하나로 묶을 수 있음'
*/

using namespace std;


int main() {
	/** 1. 시작	**/
	// 스코프로 자료형에 대한 값을 대응시킨다.

	std::tuple<int, std::string, double> person1
	{
		20, "김민수", 123.4
	};

	/** 2. make_tuple	**/
	// 자료형을 직접 정하지 않고, 전달받은 인자의 자료형을 컴파일러가 타입 추론한다.
	auto person2 = std::make_tuple(25, "김민수", 123.4);
	
	/** 3. 접근과 수정	**/
	// 접근 => std::get<인덱스>(튜플객체) 를 사용한다.
	// 수정도 마찬가지로 std::get을 사용한다.

	cout << std::get<0>(person1) << '\n';	// 20
	cout << get<1>(person1) << '\n';		// 김민수
	cout << get<2>(person2) << '\n';		// 123.4

	get<0>(person1) = 30;
	// get<0>(person1) = "안녕";				// 다른 타입은 안 된다.
	cout << get<0>(person1) << '\n';

	return 0;
}