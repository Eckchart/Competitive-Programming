#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


bool has7_dec(int nr)
{
    while (nr)
    {
        if (nr % 10 == 7)
        {
            return true;
        }
        nr /= 10;
    }
    return false;
}


bool has7_oct(int nr)
{
    while (nr)
    {
        if (nr % 8 == 7)
        {
            return true;
        }
        nr /= 8;
    }
    return false;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N;
    cin >> N;

    int res = N;
    for (int nr = 1; nr <= N; ++nr)
    {
        if (has7_dec(nr) || has7_oct(nr))
        {
            --res;
        }
    }

    cout << res;
}
