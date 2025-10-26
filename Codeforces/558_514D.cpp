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
const int MAX_m = 5;
vector<int> segtree[MAX_m], a[MAX_m];


inline int merge(const int info1, const int info2)
{
    return max(info1, info2);
}


int build(const int detail_type, const int vidx, const int tl, const int tr)
{
    if (tl == tr)
    {
        return segtree[detail_type][vidx] = a[detail_type][tl];
    }
    const int tm = tl + (tr - tl) / 2;
    return segtree[detail_type][vidx] = merge(build(detail_type, 2 * vidx, tl, tm), build(detail_type, 2 * vidx + 1, tm + 1, tr));
}


int single_rmq(const int detail_type, const int vidx, const int tl, const int tr, const int ql, const int qr)
{
    if (ql > qr)
    {
        return 0;
    }
    if (tie(tl, tr) == tie(ql, qr))
    {
        return segtree[detail_type][vidx];
    }
    const int tm = tl + (tr - tl) / 2;
    return merge(single_rmq(detail_type, 2 * vidx, tl, tm, ql, min(tm, qr)), single_rmq(detail_type, 2 * vidx + 1, tm + 1, tr, max(tm + 1, ql), qr));
}


inline int all_rmq(const int n, const int m, const int ql, const int qr)
{
    int ans{};
    for (int detail_type = 0; detail_type < m; ++detail_type)
    {
        ans += single_rmq(detail_type, 1, 0, n - 1, ql, qr);
    }
    return ans;
}


int main()
{
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cin.tie(0)->sync_with_stdio(0);

    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 0; i < n; ++i)
    {
        for (int detail_type = 0; detail_type < m; ++detail_type)
        {
            int nr_details;
            cin >> nr_details;

            a[detail_type].emplace_back(nr_details);
        }
    }
    for (int detail_type = 0; detail_type < m; ++detail_type)
    {
        segtree[detail_type].resize(4 * n);
    }
    for (int detail_type = 0; detail_type < m; ++detail_type)
    {
        build(detail_type, 1, 0, n - 1);
    }
    int max_subseq_len{};
    vector<int> res_shots(m);
    for (int left{}, right{}; left < n; ++left)
    {
        for ( ; right < n && all_rmq(n, m, left, right) <= k; ++right)
            ;
        // Actual current subsequence is [left, right - 1].
        if (right - left > max_subseq_len)
        {
            max_subseq_len = right - left;
            for (int detail_type = 0; detail_type < m; ++detail_type)
            {
                res_shots[detail_type] = single_rmq(detail_type, 1, 0, n - 1, left, right - 1);
            }
        }
    }
    for (int detail_type = 0; detail_type < m; ++detail_type)
    {
        cout << res_shots[detail_type] << " ";
    }
}
