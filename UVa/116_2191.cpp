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
const int MAX_N = 2e5;
vector<int> arr(MAX_N), segtree(4 * MAX_N);


inline int merge(const int nr1, const int nr2)
{
    return nr1 + nr2;
}


inline int build(const int vidx, const int tl, const int tr)
{
    if (tl == tr)
    {
        return segtree[vidx] = arr[tl];
    }
    const int tm = tl + (tr - tl) / 2;
    return segtree[vidx] = merge(build(2 * vidx, tl, tm), build(2 * vidx + 1, tm + 1, tr));
}


inline int measure_query(const int vidx, const int tl, const int tr, const int qleft, const int qright)
{
    if (qleft > qright)
    {
        return 0;
    }
    if (tie(tl, tr) == tie(qleft, qright))
    {
        return segtree[vidx];
    }
    const int tm = tl + (tr - tl) / 2;
    return merge(measure_query(2 * vidx, tl, tm, qleft, min(tm, qright)), measure_query(2 * vidx + 1, tm + 1, tr, max(tm + 1, qleft), qright));
}


inline int set_query(const int vidx, const int tl, const int tr, const int qpos, const int qnew_val)
{
    if (tl == tr)
    {
        return segtree[vidx] = qnew_val;
    }
    const int tm = tl + (tr - tl) / 2;
    if (qpos <= tm)
    {
        segtree[vidx] = merge(set_query(2 * vidx, tl, tm, qpos, qnew_val), segtree[2 * vidx + 1]);
    }
    else
    {
        segtree[vidx] = merge(segtree[2 * vidx], set_query(2 * vidx + 1, tm + 1, tr, qpos, qnew_val));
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

    int N;
    for (int CASE_NR = 1; cin >> N, N; ++CASE_NR)
    {
        cout << &"\nCase "[CASE_NR == 1] << CASE_NR << ":\n";
        for (int i = 0; i < N; ++i)
        {
            cin >> arr[i];
        }
        build(1, 0, N - 1);
        string action;
        while (cin >> action, action != "END")
        {
            if (action == "S")
            {
                int x, r;
                cin >> x >> r;
                --x;
                set_query(1, 0, N - 1, x, r);
            }
            else  // action = "M".
            {
                int x, y;
                cin >> x >> y;
                --x, --y;
                cout << measure_query(1, 0, N - 1, x, y) << "\n";
            }
        }
    }
}


// ICPC LiveArchive.
