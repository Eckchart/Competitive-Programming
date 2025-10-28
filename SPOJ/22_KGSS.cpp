// Merge Sort Tree solution:
/*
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

    int N;
    cin >> N;
    vector<int> A(N);
    for (auto &nr : A)
    {
        cin >> nr;
    }

    vector<multiset<int>> segtree(4 * N);
    auto build = [&](auto &self, const int vidx, const int tl, const int tr) -> void
    {
        if (tl == tr)
        {
            segtree[vidx].emplace(A[tl]);
            return;
        }
        const int tm = (tl + tr) / 2;
        self(self, 2 * vidx, tl, tm);
        self(self, 2 * vidx + 1, tm + 1, tr);
        // See https://codeforces.com/blog/entry/57425?#comment-410793.
        merge(begin(segtree[2 * vidx]), end(segtree[2 * vidx]), begin(segtree[2 * vidx + 1]), end(segtree[2 * vidx + 1]), inserter(segtree[vidx], end(segtree[vidx])));
    };

    auto update = [&](auto &self, const int vidx, const int tl, const int tr, const int qpos, const int qval) -> void
    {
        segtree[vidx].erase(segtree[vidx].find(A[qpos]));
        segtree[vidx].emplace(qval);
        if (tl == tr)
        {
            A[tl] = qval;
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
    };

    auto sumq = [&](const int ql, const int qr) -> int
    {
        vector<int> cand_nrs;
        auto query = [&](auto &self, const int vidx, const int tl, const int tr, const int ql, const int qr) -> void
        {
            if (ql > qr)
            {
                return;
            }
            if (tie(tl, tr) == tie(ql, qr))
            {
                auto it = prev(end(segtree[vidx]));
                cand_nrs.emplace_back(*it);
                if (tl ^ tr)
                {
                    cand_nrs.emplace_back(*--it);
                }
                return;
            }
            const int tm = (tl + tr) / 2;
            self(self, 2 * vidx, tl, tm, ql, min(tm, qr));
            self(self, 2 * vidx + 1, tm + 1, tr, max(tm + 1, ql), qr);
        };

        query(query, 1, 0, N - 1, ql, qr);
        int res{};
        for (int i = 0, len = cand_nrs.size(); i + 1 < len; ++i)
        {
            for (int j = i + 1; j < len; ++j)
            {
                res = max(res, cand_nrs[i] + cand_nrs[j]);
            }
        }
        return res;
    };

    build(build, 1, 0, N - 1);
    int Q;
    cin >> Q;
    while (Q--)
    {
        char qtype;
        int a, b;
        cin >> qtype >> a >> b;
        if (qtype == 'U')
        {
            --a;
            update(update, 1, 0, N - 1, a, b);
        }
        else
        {
            --a, --b;
            cout << sumq(a, b) << "\n";
        }
    }
}
*/


// Non Merge Sort Tree solution:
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

    int N;
    cin >> N;
    vector<int> A(N);
    for (auto &nr : A)
    {
        cin >> nr;
    }

    // .first = max;
    // .second = 2nd max.
    vector<pi> st(4 * N);

    auto merge = [&](const pi &info1, const pi &info2) -> pi
    {
        return {max(info1.first, info2.first), max({info1.second, info2.second, min(info1.first, info2.first)})};
    };

    auto build = [&](auto &self, const int vidx, const int tl, const int tr) -> pi
    {
        if (tl == tr)
        {
            return st[vidx] = {A[tl], -1e9};
        }
        const int tm = (tl + tr) / 2;
        return st[vidx] = merge(self(self, 2 * vidx, tl, tm), self(self, 2 * vidx + 1, tm + 1, tr));
    };

    auto upd = [&](auto &self, const int vidx, const int tl, const int tr, const int qpos, const int qval) -> void
    {
        if (tl == tr)
        {
            // No need to change A!
            st[vidx] = {qval, -1};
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
        st[vidx] = merge(st[2 * vidx], st[2 * vidx + 1]);
    };

    auto sumq = [&](const int ql, const int qr) -> int
    {
        auto query = [&](auto &self, const int vidx, const int tl, const int tr, const int ql, const int qr) -> pi
        {
            if (ql > qr)
            {
                return {-1, -1};
            }
            if (tie(tl, tr) == tie(ql, qr))
            {
                return st[vidx];
            }
            const int tm = (tl + tr) / 2;
            return merge(self(self, 2 * vidx, tl, tm, ql, min(tm, qr)), self(self, 2 * vidx + 1, tm + 1, tr, max(tm + 1, ql), qr));
        };

        const auto res = query(query, 1, 0, N - 1, ql, qr);
        return res.first + res.second;
    };

    build(build, 1, 0, N - 1);
    int Q;
    cin >> Q;
    while (Q--)
    {
        char qtype;
        int a, b;
        cin >> qtype >> a >> b;
        if (qtype == 'U')
        {
            --a;
            upd(upd, 1, 0, N - 1, a, b);
        }
        else
        {
            --a, --b;
            cout << sumq(a, b) << "\n";
        }
    }
}
