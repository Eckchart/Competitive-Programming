#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#endif
#define cin ::cin
#define cout ::cout


void secventa(int &n)
{
    int p = 1, t = 0, last_dig = -1;
    while (n)
    {
        t = p * (n % 10) + t;
        if (n % 10 == 2 && last_dig == 2)
        {
            t -= 2 * (p / 10);
        }
        p *= 10;
        last_dig = n % 10;
        n /= 10;
    }
    n = t;
}
