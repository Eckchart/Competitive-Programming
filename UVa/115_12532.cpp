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
vector<int> X, segtree;


inline int merge(const int nr1, const int nr2)
{
    if (nr1 == 0 || nr2 == 0)
    {
        return 0;
    }
    if ((nr1 > 0 && nr2 > 0) || (nr1 < 0 && nr2 < 0))
    {
        return 1;
    }
    return -1;
}


int build(const int vidx, const int tleft, const int tright)
{
    if (tleft == tright)
    {
        return segtree[vidx] = X[tleft];
    }
    const int tm = tleft + (tright - tleft) / 2;
    return segtree[vidx] = merge(build(2 * vidx, tleft, tm), build(2 * vidx + 1, tm + 1, tright));
}


int prod_query(const int vidx, const int tleft, const int tright, const int qleft, const int qright)
{
    if (qleft > qright)
    {
        return 1;
    }
    if (tie(tleft, tright) == tie(qleft, qright))
    {
        return segtree[vidx];
    }
    const int tm = tleft + (tright - tleft) / 2;
    return merge(prod_query(2 * vidx, tleft, tm, qleft, min(tm, qright)), prod_query(2 * vidx + 1, tm + 1, tright, max(tm + 1, qleft), qright));
}


int change_query(const int vidx, const int tleft, const int tright, const int qpos, const int qval)
{
    if (tleft == tright)
    {
        return segtree[vidx] = qval;
    }
    const int tm = tleft + (tright - tleft) / 2;
    if (qpos <= tm)
    {
        segtree[vidx] = merge(change_query(2 * vidx, tleft, tm, qpos, qval), segtree[2 * vidx + 1]);
    }
    else
    {
        segtree[vidx] = merge(segtree[2 * vidx], change_query(2 * vidx + 1, tm + 1, tright, qpos, qval));
    }
    return segtree[vidx];
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif

    int N, K;
    while (cin >> N >> K)
    {
        X.resize(N);
        for (auto &nr : X)
        {
            cin >> nr;
            if (nr > 0)
            {
                nr = 1;
            }
            else if (nr == 0)
            {
                nr = 0;
            }
            else
            {
                nr = -1;
            }
        }

        segtree.resize(4 * N);
        build(1, 0, N - 1);
        while (K--)
        {
            char command;
            cin >> command;
            if (command == 'C')
            {
                int I, V;
                cin >> I >> V;
                --I;
                change_query(1, 0, N - 1, I, V);
            }
            else  // command = 'P'
            {
                int I, J;
                cin >> I >> J;
                --I, --J;

                const int res = prod_query(1, 0, N - 1, I, J);
                if (res == 1)
                {
                    cout << "+";
                }
                else if (res == 0)
                {
                    cout << "0";
                }
                else
                {
                    assert(res == -1);
                    cout << "-";
                }
            }
        }
        cout << "\n";
    }
}
