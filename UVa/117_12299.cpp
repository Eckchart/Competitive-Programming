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
vector<int> a, segtree;


inline int merge(const int info1, const int info2)
{
    return min(info1, info2);
}


inline int build(const int vidx, const int tl, const int tr)
{
    if (tl == tr)
    {
        return segtree[vidx] = a[tl];
    }
    const int tm = tl + (tr - tl) / 2;
    return segtree[vidx] = merge(build(2 * vidx, tl, tm), build(2 * vidx + 1, tm + 1, tr));
}


inline void modq(const int vidx, const int tl, const int tr, const int old_idx, const int new_val)
{
    if (tl == tr)
    {
        segtree[vidx] = a[old_idx] = new_val;
        return;
    }
    const int tm = tl + (tr - tl) / 2;
    if (old_idx <= tm)
    {
        modq(vidx * 2, tl, tm, old_idx, new_val);
    }
    else
    {
        modq(vidx * 2 + 1, tm + 1, tr, old_idx, new_val);
    }
    segtree[vidx] = merge(segtree[2 * vidx], segtree[2 * vidx + 1]);
}


inline int rmq(const int vidx, const int tl, const int tr, const int ql, const int qr)
{
    if (ql > qr)
    {
        return 2e9;
    }
    if (tie(tl, tr) == tie(ql, qr))
    {
        return segtree[vidx];
    }
    const int tm = tl + (tr - tl) / 2;
    return merge(rmq(vidx * 2, tl, tm, ql, min(tm, qr)), rmq(vidx * 2 + 1, tm + 1, tr, max(tm + 1, ql), qr));
}


int main()
{
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cin.tie(0)->sync_with_stdio(0);

    int n, q;
    cin >> n >> q;
    a.resize(n);
    for (auto &nr : a)
    {
        cin >> nr;
    }
    segtree.resize(4 * n);
    build(1, 0, n - 1);
    while (q--)
    {
        string operation;
        cin >> operation;
        
        if (operation.front() == 'q')
        {
            const int left = stoi(operation.substr(6, operation.find(",") - 6 + 1)) - 1;
            const int right = stoi(string(begin(operation) + operation.find(",") + 1, prev(end(operation)))) - 1;
            cout << rmq(1, 0, n - 1, left, right) << "\n";
        }
        else
        {
            vector<int> idxs;
            int cur_idx{};
            for (int i = 6; operation[i] != ')'; ++i)
            {
                if (operation[i] == ',')
                {
                    idxs.emplace_back(cur_idx - 1);
                    cur_idx = 0;
                }
                else
                {
                    cur_idx = 10 * cur_idx + operation[i] - '0';
                }
            }
            idxs.emplace_back(cur_idx - 1);
            const int nr_idxs = idxs.size(), aux_nr = a[idxs.front()];
            for (int i = 0; i < nr_idxs - 1; ++i)
            {
                modq(1, 0, n - 1, idxs[i], a[idxs[i + 1]]);
            }
            modq(1, 0, n - 1, idxs.back(), aux_nr);
        }
    }
}
