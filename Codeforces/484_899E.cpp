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

    int n;
    cin >> n;
    vector<int> nrs(n);
    for (auto &nr : nrs)
    {
        cin >> nr;
    }

    set<pi> segs;
    for (int i = 0; i < n; ++i)
    {
        int cur_cnt, start_idx{i};
        for (cur_cnt = 1; i + 1 < n && nrs[i] == nrs[i + 1]; ++i, ++cur_cnt)
            ;
        segs.emplace(start_idx, cur_cnt);
    }

    struct comp
    {
        inline bool operator()(const pi &a, const pi &b)
        {
            if (a.first == b.first)
            {
                return a.second < b.second;
            }
            return a.first > b.first;
        }
    };
    set<pi, comp> del_order;
    for (const auto &seg : segs)
    {
        del_order.emplace(seg.second, seg.first);
    }
    int ans;
    for (ans = 0; !del_order.empty(); ++ans)
    {
        const auto cur_seg = *begin(del_order);
        del_order.erase(begin(del_order));

        assert(!segs.empty());
        const auto to_del_seg = segs.find({cur_seg.second, cur_seg.first});

        // Check if cur. seg. is *not* at one of the 2 borders (in which case we've
        // more work to do).
        if (to_del_seg != begin(segs) && next(to_del_seg) != end(segs))
        {
            const auto left_seg = prev(to_del_seg);
            const auto right_seg = next(to_del_seg);
            if (nrs[(*left_seg).first] == nrs[(*right_seg).first])
            {
                const pi new_seg = {(*left_seg).first, (*left_seg).second + (*right_seg).second};
                segs.emplace(new_seg);
                del_order.insert({new_seg.second, new_seg.first});
                // It *is* important that you erase from 'del_order' *BEFORE* erasing from 'segs'
                // (otherwise you'll invalidate the iterator(s) and (possibly) get an error)!!!
                del_order.erase(del_order.find({(*left_seg).second, (*left_seg).first}));
                del_order.erase(del_order.find({(*right_seg).second, (*right_seg).first}));
                segs.erase(left_seg), segs.erase(right_seg);
            }
        }
        segs.erase(to_del_seg);
    }

    cout << ans;
}


// Time complexity is quite obivously O(n * log(n)).
// BTW: see https://codeforces.com/contest/899/submission/33338741 for a DSU sol.
