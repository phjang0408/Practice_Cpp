#include <iostream>
#include <tuple>
#include <string>

using namespace std;

// 함수에서 여러 값을 튜플로 반환한다.
tuple<int, string, double> GetPlayerInfo()
{
    return {100, "김민수", 75.5};
}

int main()
{
    /** 1. 튜플 반환 **/
    // 함수가 반환한 세 가지 데이터가 하나의 튜플로 전달된다.
    auto player = GetPlayerInfo();


    /** 2. 구조적 바인딩 **/
    // 튜플의 각 원소를 개별 변수에 대응시킨다.
    auto [hp, name, speed] = player;

    cout << hp << '\n';       // 100
    cout << name << '\n';     // 김민수
    cout << speed << '\n';    // 75.5


    /** 3. 한 번에 처리하기 **/
    // 튜플을 반환받으면서 바로 구조적 바인딩할 수도 있다.
    auto [hp2, name2, speed2] = GetPlayerInfo();

    cout << hp2 << '\n';      // 100
    cout << name2 << '\n';    // 김민수
    cout << speed2 << '\n';   // 75.5

    return 0;
}