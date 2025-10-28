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
vector<int> segtree;
// 'to_propagate' can take 4 vals.:
// -1 -> inverse (flip);
// 0 -> barbary;
// 1 -> buccaneer;
// 2 -> none (default).
vector<int> to_propagate;
enum { INVERSE = -1, BARBARY, BUCCANEER, NONE };


inline int merge(const int info1, const int info2)
{
    return info1 + info2;
}


int build(const int vidx, const int tl, const int tr, const string &str)
{
    if (tl == tr)
    {
        return segtree[vidx] = str[tl] == BUCCANEER + '0';
    }
    const int tm = (tl + tr) / 2;
    return segtree[vidx] = merge(build(2 * vidx, tl, tm, str), build(2 * vidx + 1, tm + 1, tr, str));
}


void propagate(const int vidx, const int tl, const int tr, const int tm)
{
    if (to_propagate[vidx] ^ NONE)
    {
        if (to_propagate[vidx] == INVERSE)
        {
            segtree[2 * vidx] = (tm - tl + 1) - segtree[2 * vidx];
            /* Equivalent to:
            'if (to_propagate[2 * vidx] == INVERSE)
            {
                to_propagate[2 * vidx] = NONE;
            }
            else if (to_propagate[2 * vidx] == BARBARY)
            {
                to_propagate[2 * vidx] = BUCCANEER;
            }
            else if (to_propagate[2 * vidx] == BUCCANEER)
            {
                to_propagate[2 * vidx] = BARBARY;
            }
            else  // to_propagate[2 * vidx] = NONE.
            {
                to_propagate[2 * vidx] = INVERSE;
            }'
            heh.
            */
            to_propagate[2 * vidx] = 1 - to_propagate[2 * vidx];
            segtree[2 * vidx + 1] = (tr - (tm + 1) + 1) - segtree[2 * vidx + 1];
            to_propagate[2 * vidx + 1] = 1 - to_propagate[2 * vidx + 1];
        }
        else if (to_propagate[vidx] == BARBARY)
        {
            segtree[2 * vidx] = 0;
            to_propagate[2 * vidx] = BARBARY;
            segtree[2 * vidx + 1] = 0;
            to_propagate[2 * vidx + 1] = BARBARY;
        }
        else  // to_propagate[vidx] = BUCCANEER.
        {
            segtree[2 * vidx] = tm - tl + 1;
            to_propagate[2 * vidx] = BUCCANEER;
            segtree[2 * vidx + 1] = tr - (tm + 1) + 1;
            to_propagate[2 * vidx + 1] = BUCCANEER;
        }
        to_propagate[vidx] = NONE;
    }
}


void modq(const int vidx, const int tl, const int tr, const int ql, const int qr, const int modq_type)
{
    if (ql > qr)
    {
        return;
    }
    if (tie(tl, tr) == tie(ql, qr))
    {
        if (modq_type == INVERSE)
        {
            segtree[vidx] = (tr - tl + 1) - segtree[vidx];
            to_propagate[vidx] = 1 - to_propagate[vidx];
        }
        else if (modq_type == BARBARY)
        {
            segtree[vidx] = 0;
            to_propagate[vidx] = BARBARY;
        }
        else  // modq_type = BUCCANEER.
        {
            segtree[vidx] = tr - tl + 1;
            to_propagate[vidx] = BUCCANEER;
        }
        return;
    }
    const int tm = (tl + tr) / 2;
    propagate(vidx, tl, tr, tm);
    modq(2 * vidx, tl, tm, ql, min(tm, qr), modq_type);
    modq(2 * vidx + 1, tm + 1, tr, max(tm + 1, ql), qr, modq_type);
    segtree[vidx] = merge(segtree[2 * vidx], segtree[2 * vidx + 1]);
}


int cntq(const int vidx, const int tl, const int tr, const int ql, const int qr)
{
    if (ql > qr)
    {
        return 0;
    }
    if (tie(tl, tr) == tie(ql, qr))
    {
        return segtree[vidx];
    }
    const int tm = (tl + tr) / 2;
    propagate(vidx, tl, tr, tm);
    return merge(cntq(2 * vidx, tl, tm, ql, min(tm, qr)), cntq(2 * vidx + 1, tm + 1, tr, max(tm + 1, ql), qr));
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
    for (int CASE_IDX = 1; CASE_IDX <= T; ++CASE_IDX)
    {
        cout << "Case " << CASE_IDX << ":\n";
        
        int M;
        cin >> M;
        string pirate_desc;
        while (M--)
        {
            int times;
            string Pirates;
            for (cin >> times >> Pirates; times--; pirate_desc.append(Pirates))
                ;
        }
        const int len = pirate_desc.size();
        segtree.assign(4 * len, 0);
        to_propagate.assign(4 * len, NONE);
        build(1, 0, len - 1, pirate_desc);
        int Q;
        cin >> Q;
        int gods_query_idx{1};
        while (Q--)
        {
            char qtype;
            int a, b;
            cin >> qtype >> a >> b;
            switch (qtype)
            {
            case 'F':
                modq(1, 0, len - 1, a, b, BUCCANEER);
                break;
            case 'E':
                modq(1, 0, len - 1, a, b, BARBARY);
                break;
            case 'I':
                modq(1, 0, len - 1, a, b, INVERSE);
                break;

            default:  // 'S'.
                cout << "Q" << gods_query_idx++ << ": " << cntq(1, 0, len - 1, a, b) << "\n";
            }
        }
    }
}
