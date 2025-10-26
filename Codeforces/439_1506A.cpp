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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        ll n, m, x;
        cin >> n >> m >> x;

        const ll col1 = (x + n - 1) / n, row1 = x % n ? x % n : n;
        cout << (row1 - 1) * m + col1 << "\n";
    }
}
