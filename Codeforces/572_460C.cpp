// BS + GREEDY + SEGTREE SOL:
// See https://codeforces.com/blog/entry/13465?#comment-183903.
// BTW, the first approach described by the editorial, the one with no segtree or anything
// as advanced, just uses some pretty simple and basic sliding window techniques to get
// the value of the current element (at some index 'idx'); otherwise, from what I understood
// and all, it's identical to this one ;p (and it's prolly better that i did with with segtree
// tbh, since i got to practice it more, which was the aim of this problem after all.. (but *obviously*
// it's never bad to know all the techniques/solutions which can be used to solve a problem!!))
#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    cin.tie(0)->sync_with_stdio(0);
    
    int n, m, w;
    cin >> n >> m >> w;
    vector<int> a(n);
    for (auto &nr : a)
    {
        cin >> nr;
    }
    vector<int> segtree;

    auto build = [&](auto &self, const int vidx, const int tl, const int tr, const vector<int> &arr) -> void
    {
        if (tl == tr)
        {
            segtree[vidx] = arr[tl];
            return;
        }
        const int tm = (tl + tr) / 2;
        self(self, 2 * vidx, tl, tm, arr);
        self(self, 2 * vidx + 1, tm + 1, tr, arr);
    };

    auto propagate = [&](const int vidx) -> void
    {
        if (segtree[vidx])
        {
            segtree[2 * vidx] += segtree[vidx];
            segtree[2 * vidx + 1] += segtree[vidx];
            segtree[vidx] = 0;
        }
    };

    auto modq = [&](auto &self, const int vidx, const int tl, const int tr, const int ql, const int qr, const int qval) -> void
    {
        if (ql > qr)
        {
            return;
        }
        if (tie(tl, tr) == tie(ql, qr))
        {
            segtree[vidx] += qval;
            return;
        }
        const int tm = (tl + tr) / 2;
        propagate(vidx);
        self(self, 2 * vidx, tl, tm, ql, min(tm, qr), qval);
        self(self, 2 * vidx + 1, tm + 1, tr, max(tm + 1, ql), qr, qval);
    };

    auto getq = [&](auto &self, const int vidx, const int tl, const int tr, const int qpos) -> int
    {
        if (tl == tr)
        {
            return segtree[vidx];
        }
        const int tm = (tl + tr) / 2;
        propagate(vidx);
        if (qpos <= tm)
        {
            return self(self, 2 * vidx, tl, tm, qpos);
        }
        return self(self, 2 * vidx + 1, tm + 1, tr, qpos);
    };
    
    int left = *min_element(begin(a), end(a)), right = m + *min_element(begin(a), end(a)), ans{};
    while (left <= right)
    {
        const int mid = (left + right) / 2;
        segtree.assign(4 * n, 0);
        build(build, 1, 0, n - 1, a);
        int i{};
        for (int left_ops{m}; i < n; ++i)
        {
            for ( ; i < n && getq(getq, 1, 0, n - 1, i) >= mid; ++i)
                ;
            if (i == n)
            {
                break;
            }
            const int cur_val = getq(getq, 1, 0, n - 1, i);
            if (mid - cur_val <= left_ops)
            {
                left_ops -= mid - cur_val;
                modq(modq, 1, 0, n - 1, i, min(n - 1, i + w - 1), mid - cur_val);
            }
            else
            {
                break;
            }
        }
        if (i == n)
        {
            // We were able to obtain 'mid' as the minimum element of the array after the operations.
                /* assert(mid > ans); */
            ans = mid;
            left = mid + 1;
        }
        else
        {
            // We were *not* able to obtain 'mid' as the minimum element of the array after the operations.
            right = mid - 1;
        }
    }
    cout << ans;
}
