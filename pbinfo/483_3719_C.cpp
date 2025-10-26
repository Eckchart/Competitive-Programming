#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int M = 1e9 + 7;


int main()
{
    ifstream cin("sdistante.in");
    ofstream cout("sdistante.out");

    string s;
    cin >> s;
    const int len = s.size();

    auto mod = [](const ll a) -> ll
    {
        return a % M;
    };

    auto hamming = [&s](const int a, const int b, const int c, const int d) -> int
    {
        assert(b - a == d - c);
        int res{};
        for (int i = a, j = c; i <= b; ++i, ++j)
        {
            res += s[i] != s[j];
        }
        return res;
    };

    ll res{};
    for (int a = 0; a <= len - 2; ++a)
    {
        for (int b = a; b <= len - 2; ++b)
        {
            for (int c = a + 1; c <= len + a - b - 1; ++c)
            {
                res = mod(res + hamming(a, b, c, c + b - a));
            }
        }
    }

    cout << res;
}
