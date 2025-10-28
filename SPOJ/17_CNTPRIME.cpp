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
const int MAX_N = 1e4, MAX_NR = 1e6;
array<int, 4 * MAX_N> segtree, val_to_prop;
array<int, MAX_N> a;
bitset<4 * MAX_N> was_marked;
bitset<MAX_NR + 1> is_prime = bitset<MAX_NR + 1>{}.set();


inline int merge(const int info1, const int info2)
{
    return info1 + info2;
}


inline void propagate(const int vidx, const int tl, const int tr)
{
    if (was_marked[vidx])
    {
        const int tm = tl + (tr - tl) / 2;
        segtree[2 * vidx] = is_prime[val_to_prop[vidx]] * (tm - tl + 1);
        val_to_prop[2 * vidx] = val_to_prop[vidx];
        was_marked[2 * vidx] = true;
        segtree[2 * vidx + 1] = is_prime[val_to_prop[vidx]] * (tr - (tm + 1) + 1);
        val_to_prop[2 * vidx + 1] = val_to_prop[vidx];
        was_marked[2 * vidx + 1] = true;
        val_to_prop[vidx] = 0;
        was_marked[vidx] = false;
    }
}


inline int build(const int vidx, const int tl, const int tr)
{
    if (tl == tr)
    {
        return segtree[vidx] = is_prime[a[tl]] * (tr - tl + 1);
    }
    const int tm = tl + (tr - tl) / 2;
    return segtree[vidx] = merge(build(2 * vidx, tl, tm), build(2 * vidx + 1, tm + 1, tr));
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


inline void modq(const int vidx, const int tl, const int tr, const int ql, const int qr, const int qnew_val)
{
    if (ql > qr)
    {
        return;
    }
    if (tie(tl, tr) == tie(ql, qr))
    {
        segtree[vidx] = is_prime[qnew_val] * (tr - tl + 1);
        val_to_prop[vidx] = qnew_val;
        was_marked[vidx] = true;
        return;
    }
    propagate(vidx, tl, tr);
    const int tm = tl + (tr - tl) / 2;
    modq(2 * vidx, tl, tm, ql, min(tm, qr), qnew_val);
    modq(2 * vidx + 1, tm + 1, tr, max(tm + 1, ql), qr, qnew_val);
    segtree[vidx] = merge(segtree[2 * vidx], segtree[2 * vidx + 1]);
}


int main()
{
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cin.tie(0)->sync_with_stdio(0);    

    auto eratosthenes = []() -> void
    {
        is_prime[0] = is_prime[1] = false;
        for (int j = 4; j <= MAX_NR; j += 2)
        {
            is_prime[j] = false;
        }
        for (int i = 3; i * i <= MAX_NR; i += 2)
        {
            if (is_prime[i])
            {
                for (int j = i * i; j <= MAX_NR; j += i)
                {
                    is_prime[j] = false;
                }
            }
        }
    };
    eratosthenes();

    int T;
    cin >> T;
    for (int CASE_NR = 1; CASE_NR <= T; ++CASE_NR)
    {
        cout << "Case " << CASE_NR << ":\n";

        int n, q;
        cin >> n >> q;
        for (int i = 0; i < n; ++i)
        {
            cin >> a[i];
        }
        build(1, 0, n - 1);
        while (q--)
        {
            int task_type;
            cin >> task_type;
            if (task_type == 0)
            {
                int x, y, v;
                cin >> x >> y >> v;
                --x, --y;
                modq(1, 0, n - 1, x, y, v);
            }
            else  // task_type = 1.
            {
                int x, y;
                cin >> x >> y;
                --x, --y;
                cout << cntq(1, 0, n - 1, x, y) << "\n";
            }
        }
        was_marked.reset();
    }
}
