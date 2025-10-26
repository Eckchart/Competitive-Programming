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
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        ll n;
        cin >> n;

        auto gcd = [](ll a, ll b) -> ll
        {
            while (b)
            {
                const ll aux = b;
                b = a % b;
                a = aux;
            }
            return a;
        };

        auto gcd_sum = [&](const ll x) -> ll
        {
            ll digs_sum{};
            for (ll aux_x = x; aux_x; digs_sum += aux_x % 10, aux_x /= 10)
                ;
            return gcd(x, digs_sum);
        };

        ll nr;
        for (nr = n; gcd_sum(nr) == 1; ++nr)
            ;
        cout << nr << "\n";
    }
}
