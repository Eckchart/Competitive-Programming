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
// .first = # left parentheses unclosed/unpaired;
// .second = # right parentheses unclosed/unpaired.
vector<pi> segtree;


inline pi merge(const pi &info1, const pi &info2)
{
    return {max(0, info1.first - info2.second) + info2.first, max(0, info2.second - info1.first) + info1.second};
}


pi build(const int vidx, const int tl, const int tr, const string &brack_word)
{
    if (tl == tr)
    {
        return segtree[vidx] = {brack_word[tl] == '(', brack_word[tl] == ')'};
    }
    const int tm = (tl + tr) / 2;
    return segtree[vidx] = merge(build(2 * vidx, tl, tm, brack_word), build(2 * vidx + 1, tm + 1, tr, brack_word));
}


void modq(const int vidx, const int tl, const int tr, const int qpos)
{
    if (tl == tr)
    {
            /* assert(qpos == tl); */
        segtree[vidx] = {1 ^ segtree[vidx].first, 1 ^ segtree[vidx].second};
        return;
    }
    const int tm = (tl + tr) / 2;
    if (qpos <= tm)
    {
        modq(2 * vidx, tl, tm, qpos);
    }
    else
    {
        modq(2 * vidx + 1, tm + 1, tr, qpos);
    }
    segtree[vidx] = merge(segtree[2 * vidx], segtree[2 * vidx + 1]);
}


inline bool checkq()
{
    return segtree[1] == make_pair(0, 0);
}


int main()
{
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cin.tie(0)->sync_with_stdio(0);

    for (int TEST_NR = 1; TEST_NR <= 10; ++TEST_NR)
    {
        cout << "Test " << TEST_NR << ":\n";

        int n;
        string brack_word;
        cin >> n >> brack_word;
        segtree.resize(4 * n);
        build(1, 0, n - 1, brack_word);
        int m;
        cin >> m;
        while (m--)
        {
            int k;
            cin >> k;
            if (k)
            {
                modq(1, 0, n - 1, --k);
            }
            else
            {
                cout << (checkq() ? "YES\n" : "NO\n");
            }
        }
    }
}


// Random note: it is not always the case that *at least* one of
// 'segtree[vidx].first', 'segtree[vidx].second' equals 0, for some valid 'vidx'.
/*
Countertest:
4
))((
*/
