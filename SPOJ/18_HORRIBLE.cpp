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
vector<ll> segtree, val_to_propagate;
vector<bool> was_marked;


inline ll merge(const ll info1, const ll info2)
{
    return info1 + info2;
}


inline void propagate(const int vidx, const int tleft, const int tright)
{
    if (was_marked[vidx])
    {
        const int tm = tleft + (tright - tleft) / 2;
        segtree[2 * vidx] += val_to_propagate[vidx] * (tm - tleft + 1);
        val_to_propagate[2 * vidx] += val_to_propagate[vidx];
        was_marked[2 * vidx] = true;
        segtree[2 * vidx + 1] += val_to_propagate[vidx] * (tright - (tm + 1) + 1);
        val_to_propagate[2 * vidx + 1] += val_to_propagate[vidx];
        was_marked[2 * vidx + 1] = true;
        val_to_propagate[vidx] = 0;
        was_marked[vidx] = false;
    }
}


inline ll sumq(const int vidx, const int tleft, const int tright, const int qleft, const int qright)
{
    if (qleft > qright)
    {
        return 0;
    }
    if (tie(tleft, tright) == tie(qleft, qright))
    {
        return segtree[vidx];
    }
    propagate(vidx, tleft, tright);
    const int tm = tleft + (tright - tleft) / 2;
    return merge(sumq(2 * vidx, tleft, tm, qleft, min(tm, qright)), sumq(2 * vidx + 1, tm + 1, tright, max(tm + 1, qleft), qright));
}


inline void modq(const int vidx, const int tleft, const int tright, const int qleft, const int qright, const int qval_to_add)
{
    if (qleft > qright)
    {
        return;
    }
    if (tie(tleft, tright) == tie(qleft, qright))
    {
        segtree[vidx] += (ll)qval_to_add * (tright - tleft + 1);
        val_to_propagate[vidx] += qval_to_add;
        was_marked[vidx] = true;
        return;
    }
    propagate(vidx, tleft, tright);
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

    int T;
    cin >> T;
    while (T--)
    {
        static int N, C;
        cin >> N >> C;
        segtree.assign(4 * N, 0), val_to_propagate.assign(4 * N, 0), was_marked.assign(4 * N, false);
        while (C--)
        {
            static int command;
            cin >> command;
            if (command == 0)
            {
                int p, q, v;
                cin >> p >> q >> v;
                --p, --q;
                modq(1, 0, N - 1, p, q, v);
            }
            else  // command = 1.
            {
                int p, q;
                cin >> p >> q;
                --p, --q;
                cout << sumq(1, 0, N - 1, p, q) << "\n";
            }
        }
    }
}
