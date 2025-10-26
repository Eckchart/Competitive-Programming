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
// #define LOCAL


int main()
{
    cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif

    int t;
    cin >> t;
    while (t--)
    {
        ll n;
        cin >> n;

        ll ans(9e18);
        for (const ll b : {0, 1})
        {
            for (const ll c : {0, 1})
            {
                const ll rem_slices = n - 8ll * b - 10ll * c;
                const ll a = (rem_slices + 5) / 6;
                if (a >= 0)
                {
                    ans = min(ans, 15ll * a + 20ll * b + 25ll * c);
                }
            }
        }

        cout << ans << "\n";
    }
}
