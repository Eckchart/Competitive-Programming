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


inline ll gcd(const ll a, const ll b)
{
    return b ? gcd(b, a % b) : a;
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n;
    cin >> n;

    vector<ll> a(n);
    ll num{}, denom{n};
    for (auto &nr : a)
    {
        cin >> nr;
        num += nr;
    }
    sort(begin(a), end(a));
    for (int i = 0; i < n; ++i)
    {
        num += 2 * a[i] * (2 * i + 1 - n);
    }

    const ll g = gcd(num, denom);
    cout << num / g << " " << denom / g;
}
