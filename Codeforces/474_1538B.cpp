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

        vector<int> nrs(n);
        int tot_sum{};
        for (auto &nr : nrs)
        {
            cin >> nr;

            tot_sum += nr;
        }
        if (tot_sum % n)
        {
            cout << "-1\n";
            continue;
        }

        const int eq_nr = tot_sum / n;
        int ans{};
        for (const auto nr : nrs)
        {
            ans += nr > eq_nr;
        }

        cout << ans << "\n";
    }
}
