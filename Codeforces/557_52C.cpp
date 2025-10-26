#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
// #endif
#define cin ::cin
#define cout ::cout
vector<ll> segtree, to_prop;
vector<int> a;


inline ll merge(const ll info1, const ll info2)
{
    return min(info1, info2);
}


inline ll build(const int vidx, const int tl, const int tr)
{
    if (tl == tr)
    {
        return segtree[vidx] = a[tl];
    }
    const int tm = tl + (tr - tl) / 2;
    return segtree[vidx] = merge(build(vidx * 2, tl, tm), build(2 * vidx + 1, tm + 1, tr));
}


inline void propagate(const int vidx)
{
    segtree[2 * vidx] += to_prop[vidx];
    to_prop[2 * vidx] += to_prop[vidx];
    segtree[2 * vidx + 1] += to_prop[vidx];
    to_prop[2 * vidx + 1] += to_prop[vidx];
    to_prop[vidx] = 0;
}


inline ll rmq(const int vidx, const int tleft, const int tright, const int qleft, const int qright)
{
    if (qleft > qright)
    {
        return 1e18;
    }
    if (tie(tleft, tright) == tie(qleft, qright))
    {
        return segtree[vidx];
    }
    propagate(vidx);
    const int tm = tleft + (tright - tleft) / 2;
    return merge(rmq(2 * vidx, tleft, tm, qleft, min(tm, qright)), rmq(2 * vidx + 1, tm + 1, tright, max(tm + 1, qleft), qright));
}


inline void modq(const int vidx, const int tleft, const int tright, const int qleft, const int qright, const int qval_to_add)
{
    if (qleft > qright)
    {
        return;
    }
    if (tie(tleft, tright) == tie(qleft, qright))
    {
        segtree[vidx] += qval_to_add;
        to_prop[vidx] += qval_to_add;
        return;
    }
    propagate(vidx);
    const int tm = tleft + (tright - tleft) / 2;
    modq(2 * vidx, tleft, tm, qleft, min(tm, qright), qval_to_add);
    modq(2 * vidx + 1, tm + 1, tright, max(tm + 1, qleft), qright, qval_to_add);
    segtree[vidx] = merge(segtree[2 * vidx], segtree[2 * vidx + 1]);
}


int main()
{
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cin.tie(0)->sync_with_stdio(0);

    int n;
    cin >> n;
    a.resize(n);
    for (auto &nr : a)
    {
        cin >> nr;
    }
    int m;
    cin >> m;
    cin.ignore();
    segtree.resize(4 * n), to_prop.resize(4 * n);
    build(1, 0, n - 1);
    while (m--)
    {
        string cur_line;
        getline(cin, cur_line);
        istringstream cur_line_str(cur_line);
        int lf, rg, v;
        cur_line_str >> lf >> rg;
        if (cur_line_str >> v)
        {
            if (lf > rg)
            {
                modq(1, 0, n - 1, lf, n - 1, v);
                modq(1, 0, n - 1, 0, rg, v);
            }
            else
            {
                modq(1, 0, n - 1, lf, rg, v);
            }
        }
        else
        {
            if (lf > rg)
            {
                cout << merge(rmq(1, 0, n - 1, lf, n - 1), rmq(1, 0, n - 1, 0, rg)) << "\n";
            }
            else
            {
                cout << rmq(1, 0, n - 1, lf, rg) << "\n";
            }
        }
    }
}
