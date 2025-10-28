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
    // You can see 'was_marked' isn't necessary here, since we make 'val_to_propagate' of current node
    // 0, after we propagate the current node's value to the current node's children,... but I'm leaving
    // it anyway in order to have a more understandable code or smthn.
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


ll sumq(const int vidx, const int tleft, const int tright, const int qleft, const int qright)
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


void modq(const int vidx, const int tleft, const int tright, const int qleft, const int qright, const int qval_to_add = 1)
{
    if (qleft > qright)
    {
        return;
    }
    if (tie(tleft, tright) == tie(qleft, qright))
    {
        segtree[vidx] += qval_to_add * (tright - tleft + 1);
        val_to_propagate[vidx] += qval_to_add;
        was_marked[vidx] = true;
        return;
    }
    propagate(vidx, tleft, tright);
    const int tm = tleft + (tright - tleft) / 2;
    modq(2 * vidx, tleft, tm, qleft, min(tm, qright));
    modq(2 * vidx + 1, tm + 1, tright, max(tm + 1, qleft), qright);
    // You actually can't do smthn like: making 'modq' function of 'long long (ll)' type and then doing
    // 'segtree[vidx] = merge(modq(2 * vidx, tleft, tm, qleft, min(tm, qright)), modq(2 * vidx + 1, tm + 1, tright, max(tm + 1, qleft), qright));'
    // because, since we're "reconstructing" the Segment Tree, we would always need for those 2 recursive calls to return the updated values of
    // 'segtree[2 * vidx]', 'segtree[2 * vidx + 1]', respectively, and that may actually *NOT* always be the case, e.g. for a "state" like:
    // 'N = 4, vidx = 3, tleft = 2, tright = 3, qleft = 2, qright = 2', and 'segtree[7] ((tleft, tright) = (3, 3))' having a non-zero value,
    // since we won't actually get the value of the right child for the second recursive call above, but rather *0*, since 'qleft' will become
    // > 'qright' ((qleft, qright) will become (3, 2)). So.... *BE CAREFUL WITH THIS*!!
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
    for (int scenario = 1; scenario <= T; ++scenario)
    {
        cout << "Scenario #" << scenario << ":\n";
        static int N, Q;
        cin >> N >> Q;

        segtree.assign(4 * N, 0), val_to_propagate.assign(4 * N, 0), was_marked.assign(4 * N, false);
        while (Q--)
        {
            static string query;
            cin >> query;
            if (query == "modification")
            {
                int A, B;
                cin >> A >> B;
                --A, --B;
                modq(1, 0, N - 1, A, B);
                cout << "OK\n";
            }
            else  // query = "answer".
            {
                int A, B;
                cin >> A >> B;
                --A, --B;
                cout << sumq(1, 0, N - 1, A, B) << "\n";
            }
        }
    }
}
