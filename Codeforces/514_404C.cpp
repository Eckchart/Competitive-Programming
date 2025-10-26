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

    int n, k;
    cin >> n >> k;

    vector<pair<int, vector<int>>> occ(n);
    for (int i = 0; i < n; ++i)
    {
        int dist;
        cin >> dist;

        occ[dist].second.emplace_back(i);
        ++occ[dist].first;
    }
    if (occ[0].first ^ 1)
    {
        return cout << "-1", 0;
    }
    for (int i = 1; i < n; ++i)
    {
        if ((ll)occ[i - 1].first * (k - !!(i - 1)) < occ[i].first)
        {
            return cout << "-1", 0;
        }
    }

    vector<pi> ans;
    ans.reserve(n);
    for (int i = 0; i + 1 < n; ++i)
    {
        for (int q = 0, cur_cnt{}; q < occ[i + 1].first; ++q)
        {
            ans.emplace_back(occ[i].second.back(), occ[i + 1].second[q]);
            if (++cur_cnt == k - !!i)
            {
                occ[i].second.pop_back();
                cur_cnt = 0;
            }
        }
    }

    cout << ans.size() << "\n";
    for (const auto &edge : ans)
    {
        cout << edge.first + 1 << " " << edge.second + 1 << "\n";
    }
}
