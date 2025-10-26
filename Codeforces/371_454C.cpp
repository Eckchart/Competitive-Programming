#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


// Fast Exponentiation with base being a rational number :O
// Guess it works without any modification if the exponent ('b', in this case)
// is still a non-negative integer; might be interesting to see how it'd be if
// the exponent were a rational number.
double fast_exp(double a, int b)
{
    double res{1};
    while (b)
    {
        if (b & 1)
        {
            res *= a;
        }
        a *= a;
        b >>= 1;
    }
    return res;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.precision(4);
    cout.flags(ios::fixed);

    int m, n;
    cin >> m >> n;

    double res{};
    for (double nr_dots{1}; nr_dots <= m; ++nr_dots)
    {
        res += nr_dots * (fast_exp(nr_dots / m, n) - fast_exp((nr_dots - 1) / m, n));
    }

    cout << res;
}
