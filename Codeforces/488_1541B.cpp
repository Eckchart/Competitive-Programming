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
        int n;
        cin >> n;

        vector<pi> nrs(n);
        for (int i = 0; i < n; ++i)
        {
            cin >> nrs[i].first;
            nrs[i].second = i + 1;
        }
        sort(begin(nrs), end(nrs));

        int ans{};
        for (int i = 0; i + 1 < n; ++i)
        {
            for (int j = i + 1; j < n && (ll)nrs[i].first * nrs[j].first <= 2 * n - 1; ++j)
            {
                ans += nrs[i].first * nrs[j].first == nrs[i].second + nrs[j].second;
            }
        }

        cout << ans << "\n";
    }
}
