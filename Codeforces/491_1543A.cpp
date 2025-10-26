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


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        ll a, b;
        cin >> a >> b;
        if (a > b)
        {
            swap(a, b);
        }

        if (a == b)
        {
            cout << "0 0\n";
        }
        else
        {
            const ll res_gcd = b - a;
            const ll min_nr_moves = min({a, res_gcd * ((a + res_gcd - 1) / res_gcd) - a, a - res_gcd * (a / res_gcd)});
            cout << res_gcd << " " << min_nr_moves << "\n";
        }
    }
}
