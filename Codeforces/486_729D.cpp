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

    int n, a, b, k;
    cin >> n >> a >> b >> k;
    string s;
    cin >> s;

    int tot_max{}, nr_segs0{};
    vector<pi> segs0;
    segs0.reserve(n);
    for (int i = 0; i < n; ++i)
    {
        int beg_seg = i, end_seg = i;
        for ( ; i + 1 < n && s[i] == s[i + 1]; ++i, ++end_seg)
            ;
        if (s[beg_seg] == '0')
        {
            if (b > end_seg - beg_seg + 1)
            {
                continue;
            }
            tot_max += (end_seg - beg_seg + 1) / b;
            segs0.emplace_back(beg_seg, end_seg);
            ++nr_segs0;
        }
    }
    vector<int> res_idxs;
    res_idxs.reserve(n);
    int rem_nr_shots = tot_max - a + 1;
    for (int i = 0; i < nr_segs0; ++i)
    {
        for (int q = segs0[i].first + b - 1; q <= segs0[i].second && rem_nr_shots > nr_segs0 - i - 1; q += b, --rem_nr_shots)
        {
            res_idxs.emplace_back(q);
        }
    }

    cout << res_idxs.size() << "\n";
    for (const int idx : res_idxs)
    {
        cout << idx + 1 << " ";
    }
}
