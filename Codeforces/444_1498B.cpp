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
        int n, W;
        cin >> n >> W;

        multiset<int, greater<int>> widths;
        while (n--)
        {
            int w;
            cin >> w;

            // ++occ[get_exp(w)];
            widths.emplace(w);
        }

        int cur_height;
        for (cur_height = 0; !widths.empty(); ++cur_height)
        {
            int cur_width_avail = W;
            while (cur_width_avail > 0)
            {
                const auto pos = widths.lower_bound(cur_width_avail);
                if (pos == end(widths))
                {
                    break;
                }
                cur_width_avail -= *pos;
                widths.erase(pos);
            }
        }
        cout << cur_height << '\n';
    }
}
