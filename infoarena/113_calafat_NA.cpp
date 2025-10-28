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
#else
ifstream cin("calafat.in");
ofstream cout("calafat.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N, M;
    cin >> N >> M;
    vector<int> nrs(N);
    for (auto &nr : nrs)
    {
        cin >> nr;
    }
    // .first = st;
    // .second = query index (in order to display the answers to the queries in the correct order ;DD).
    vector<vector<pi>> queries(N);
    for (int idx = 0; idx < M; ++idx)
    {
        int st, dr;
        cin >> st >> dr;
        --st, --dr;
        queries[dr].emplace_back(st, idx);
    }
    vector<ll> st(4 * N);

    auto merge = [&](const ll info1, const ll info2) -> ll
    {
        return info1 + info2;
    };

    auto modq = [&](auto &self, const int vidx, const int tl, const int tr, const int qpos, const int qval) -> void
    {
        if (tl == tr)
        {
            st[vidx] += qval;
            return;
        }
        const int tm = (tl + tr) / 2;
        if (qpos <= tm)
        {
            self(self, 2 * vidx, tl, tm, qpos, qval);
        }
        else
        {
            self(self, 2 * vidx + 1, tm + 1, tr, qpos, qval);
        }
        st[vidx] = merge(st[vidx * 2], st[vidx * 2 + 1]);
    };

    auto sumq = [&](auto &self, const int vidx, const int tl, const int tr, const int ql, const int qr) -> ll
    {
        if (ql > qr)
        {
            return 0;
        }
        if (tie(tl, tr) == tie(ql, qr))
        {
            return st[vidx];
        }
        const int tm = (tl + tr) / 2;
        return merge(self(self, 2 * vidx, tl, tm, ql, min(tm, qr)), self(self, 2 * vidx + 1, tm + 1, tr, max(tm + 1, ql), qr));
    };

    vector<ll> anss(M);
    vector<int> cur_last_idx(N + 1, -1);
    for (int cur_dr = 0; cur_dr < N; ++cur_dr)
    {
        if (cur_last_idx[nrs[cur_dr]] == -1)
        {
            cur_last_idx[nrs[cur_dr]] = cur_dr;
        }
        else
        {
            modq(modq, 1, 0, N - 1, cur_last_idx[nrs[cur_dr]], cur_dr - cur_last_idx[nrs[cur_dr]]);
            cur_last_idx[nrs[cur_dr]] = cur_dr;
        }
        for (const auto &query : queries[cur_dr])
        {
            anss[query.second] = sumq(sumq, 1, 0, N - 1, query.first, cur_dr);
        }
    }
    for (const auto ans : anss)
    {
        cout << ans << "\n";
    }
}
