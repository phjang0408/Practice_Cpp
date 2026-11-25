#include <iostream>
#include <tuple>		
#include <string>
/*	02
	원소를 변수에 매칭하기, tie와 ignore
	원소가 많아지면, 매번 인덱스로 접근하기 버거워진다.

	이때, tie를 사용하여 변수로 참조시킬 수 있고,
	ignore로 원소를 무시하고 넘어갈 수 있다.
*/

using namespace std;


int main() {
	/* 1. std::tie() */
	auto person = make_tuple(20, "안철수", 123.4);

	int age;
	std::string name;
	double height;

	std::tie(age, name, height) = person;	// std::tie 사용

	cout << age << '\n';
	cout << name << '\n';
	cout << height << '\n';

	/* 2. std::ignore() */

	auto person2 = make_tuple(40, "김민수", 321.4);

	int age2;
	double height2;

	std::tie(age2, std::ignore, height2) = person2;	// std::ignore 사용
	return 0;
}