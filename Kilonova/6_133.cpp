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
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("dulciuri.in");
ofstream cout("dulciuri.out");
#endif
#define cin ::cin
#define cout ::cout
const int MAX_COORD = 1e6;
vector<int> stx(4 * MAX_COORD), sty(4 * MAX_COORD);


inline int merge(const int info1, const int info2)
{
    return info1 + info2;
}


void modq(const int vidx, const int tl, const int tr, const int qidx, const int val_to_add, vector<int> &st)
{
    if (tl == tr)
    {
        st[vidx] += val_to_add;
        return;
    }
    const int tm = (tl + tr) / 2;
    if (qidx <= tm)
    {
        modq(2 * vidx, tl, tm, qidx, val_to_add, st);
    }
    else
    {
        modq(2 * vidx + 1, tm + 1, tr, qidx, val_to_add, st);
    }
    st[vidx] = merge(st[2 * vidx], st[2 * vidx + 1]);
}


int sumq(const int vidx, const int tl, const int tr, const int ql, const int qr, vector<int> &st)
{
    if (ql > qr)
    {
        return 0;
    }
    if (tie(tl, tr) == tie(ql, qr))
    {
        return st[vidx];
    }
    const int tm = (tl + tr) / 2;
    return merge(sumq(2 * vidx, tl, tm, ql, min(tm, qr), st), sumq(2 * vidx + 1, tm + 1, tr, max(tm + 1, ql), qr, st));
}


int main()
{
    cout.precision(7);
    cout.flags(ios::fixed);

    int Q;
    cin >> Q;
    while (Q--)
    {
        int qtype;
        cin >> qtype;
        if (qtype == 1)
        {
            int x, v;
            cin >> x >> v;
            modq(1, 0, MAX_COORD, x, v, stx);
        }
        else if (qtype == 2)
        {
            int y, v;
            cin >> y >> v;
            modq(1, 0, MAX_COORD, y, v, sty);
        }
        else
        {
            int x1, y1, x2, y2;
            cin >> x1 >> y1 >> x2 >> y2;
            if (x1 > x2)
            {
                swap(x1, x2);
            }
            if (y1 > y2)
            {
                swap(y1, y2);
            }
            double ansx{}, ansy{};
            if (x1 == x2)
            {
                ansx += sumq(1, 0, MAX_COORD, x1, x1, stx);
            }
            else
            {
                ansx += sumq(1, 0, MAX_COORD, x1, x2 - 1, stx);
                ansx /= x2 - x1;
            }
            if (y1 == y2)
            {
                ansy += sumq(1, 0, MAX_COORD, y1, y1, sty);
            }
            else
            {
                ansy += sumq(1, 0, MAX_COORD, y1, y2 - 1, sty);
                ansy /= y2 - y1;
            }
            cout << ansx + ansy << '\n';
        }
    }
}
