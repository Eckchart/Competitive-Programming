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
vector<int> segtree;
vector<bool> was_marked;


inline int merge(const int info1, const int info2)
{
    return info1 + info2;
}


inline void propagate(const int vidx, const int tl, const int tr)
{
    if (was_marked[vidx])
    {
        const int tm = tl + (tr - tl) / 2;
        segtree[2 * vidx] = (tm - tl + 1) - segtree[2 * vidx];
        was_marked[2 * vidx] = 1 - was_marked[2 * vidx];
        segtree[2 * vidx + 1] = (tr - (tm + 1) + 1) - segtree[2 * vidx + 1];
        was_marked[2 * vidx + 1] = 1 - was_marked[2 * vidx + 1];
        was_marked[vidx] = false;  // = 1 - was_marked[vidx];
    }
}


inline void modq(const int vidx, const int tl, const int tr, const int ql, const int qr)
{
    if (ql > qr)
    {
        return;
    }
    if (tie(tl, tr) == tie(ql, qr))
    {
        segtree[vidx] = (tr - tl + 1) - segtree[vidx];
        was_marked[vidx] = 1 - was_marked[vidx];
        return;
    }
    propagate(vidx, tl, tr);
    const int tm = tl + (tr - tl) / 2;
    modq(2 * vidx, tl, tm, ql, min(tm, qr));
    modq(2 * vidx + 1, tm + 1, tr, max(tm + 1, ql), qr);
    segtree[vidx] = merge(segtree[2 * vidx], segtree[2 * vidx + 1]);
}


inline int cntq(const int vidx, const int tl, const int tr, const int ql, const int qr)
{
    if (ql > qr)
    {
        return 0;
    }
    if (tie(tl, tr) == tie(ql, qr))
    {
        return segtree[vidx];
    }
    propagate(vidx, tl, tr);
    const int tm = tl + (tr - tl) / 2;
    return merge(cntq(2 * vidx, tl, tm, ql, min(tm, qr)), cntq(2 * vidx + 1, tm + 1, tr, max(tm + 1, ql), qr));
}


int main()
{
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cin.tie(0)->sync_with_stdio(0);    

    int N, M;
    cin >> N >> M;
    segtree.resize(4 * N), was_marked.resize(4 * N);
    while (M--)    
    {
        int operation_type, S, E;
        cin >> operation_type >> S >> E;
        --S, --E;

        if (operation_type == 0)
        {
            modq(1, 0, N - 1, S, E);
        }
        else  // operation_type = 1.
        {
            cout << cntq(1, 0, N - 1, S, E) << "\n";
        }
    }
}
