#include <bits/stdc++.h>

using namespace std;

void PrintV(const vector<int> v)
{
    for (int i = 0; i < v.size(); i++)
    {
        cout << v[i] << " ";
    }
    cout << '\n';
}

int main()
{
    int a[] = {1, 2, 3};
    bool flag = 1;
    do
    {
        flag = next_permutation(a, a + 3);
        cout << "flag " << flag << '\n';
        for (int i : a)
            cout << i << " ";
        cout << '\n';
    } while (flag);

    return 0;
}