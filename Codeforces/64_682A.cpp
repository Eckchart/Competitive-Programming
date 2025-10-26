#include <iostream>
#include <cmath>
using namespace std;
long long nrs[6];


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    long long res = 0;
    cin >> n >> m;

    for (int i = 1; i <= 5; ++i)
    {
        nrs[i] = floor((n - i) / 5.0) + 1;
    }

    for (int i = 1; i <= 5; ++i)
    {
        res += nrs[i] * ((m + i) / 5) - nrs[i] * !(i % 5);
    }

    cout << res;
}