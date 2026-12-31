#include <bits/stdc++.h>
using namespace std;

// 기본적으로는 do-while + next_permutation, prev_permutation 패턴.
// 여기서는 재귀로도 구현할 수 있다는 점만 알아둔다.
// 재귀에서는 swap - 재귀 - swap원복 패턴이다.
int a[3] = {1, 2, 3};
int n = 3, r = 3; 

void print()
{
    for (int i = 0; i < r; i++)
    {
        cout << a[i] << " ";
    }
    cout << "\n";
}
void makePermutation(int n, int r, int depth)
{
    if (r == depth)
    {
        print();
        return;
    }
    for (int i = depth; i < n; i++)
    {
        swap(a[i], a[depth]);   // depth를 기반으로 swap 진행
        makePermutation(n, r, depth + 1);
        swap(a[i], a[depth]);   // 위 swap을 '원상복구'
    }
    return;
}
int main()
{
    makePermutation(n, r, 0);
    return 0;
}