
#include <iostream>
#include <tuple>
#include <string>

using namespace std;

/*
    구조체 : 데이터에 이름을 부여하고, 구조와 기능을 정의한다.
    튜플   : 서로 다른 자료형의 데이터를 순서대로 묶는다.
*/

// 구조체 선언
struct Player
{
    int hp;
    string name;
    double speed;
};

int main()
{
    /** 1. 구조체 **/
    // 멤버 이름으로 각각의 데이터에 접근한다.
    Player player1{100, "김민수", 75.5};

    cout << player1.hp << '\n';
    cout << player1.name << '\n';
    cout << player1.speed << '\n';

    // 멤버 함수 등 기능을 추가할 수 있다.
    player1.hp = 80;


    /** 2. 튜플 **/
    // 서로 다른 자료형을 하나의 객체로 묶는다.
    auto player2 = make_tuple(100, string("김민수"), 75.5);

    // 인덱스 번호로 각각의 데이터에 접근한다.
    cout << get<0>(player2) << '\n';
    cout << get<1>(player2) << '\n';
    cout << get<2>(player2) << '\n';

    // 원소 수정도 가능하다.
    get<0>(player2) = 80;

    return 0;
}
