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
        int n, l, r;
        cin >> n >> l >> r;

        vector<int> nrs(n);
        for (auto &nr : nrs)
        {
            cin >> nr;
        }
        sort(begin(nrs), end(nrs));

        ll ans{};
        for (int i = 0; i + 1 < n; ++i)
        {
            const int cur_nr = nrs[i];

            auto p = upper_bound(begin(nrs) + i + 1, end(nrs), r - cur_nr);
            ans += p - begin(nrs) - i;
            p = upper_bound(begin(nrs) + i + 1, end(nrs), l - 1 - cur_nr);
            ans -= p - begin(nrs) - i;
        }

        cout << ans << "\n";
    }
}
