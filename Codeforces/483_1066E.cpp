#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int M = 998244353;


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n, m;
    string a, b;
    cin >> n >> m >> a >> b;
    if (n < m)
    {
        a = string(m - n, '0') + a;
        n = m;
    }
    else if (m < n)
    {
        b = string(n - m, '0') + b;
        m = n;
    }

    ll suf{}, res{}, pow2{1};
    for (int i = n - 1; ~i; --i)
    {
        suf = (suf + pow2 * (a[i] == '1')) % M;
        res = (res + suf * (b[i] == '1')) % M;
        pow2 = (pow2 * 2) % M;
    }
    cout << res;
}
