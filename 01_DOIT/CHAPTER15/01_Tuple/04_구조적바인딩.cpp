#include <iostream>
#include <string>

/* 04
	구조적 바인딩이란, 한 객체에 묶인 여러 데이터를, 개별 변수로 분해하여 사용하는 문법이다.
	기존의 tie보다 더 간단하며, [C++17]부터 사용할 수 있다. 

    대표적으로 구조체, 배열, 튜플에 적용할 수 있다.
*/

using namespace std;

struct Player {
	int hp; 	
	string name;	
	double speed;
};

int main() {
	/**  1. 구조체 생성 **/
	Player pla{ 100, "민수", 75.5 };

	/**  2. 구조적 바인딩 **/
	// 구조체의 멤버들을 각각 변수에 대응시킨다.
	// 기본문법 : "auto [변수1, 변수2, ...] = 객체;"

	auto [hp, name, speed] = pla;

	cout << hp << '\n';       // 100
	cout << name << '\n';     // 민수
	cout << speed << '\n';    // 75.5

	// 3. 기존 방식
	int e_hp = pla.hp;
	string e_name = pla.name;
	double e_speed = pla.speed;

	/**  4. 복사인가 참조인가 **/
	// auto는 복사, auto& 는 참조, const auto& 는 읽기전용 참조이다.

	auto [hp, name, speed] = pla;
	auto& [hp, name, speed] = pla;
	const auto& [hp, name, speed] = pla;
	
	return 0;
}