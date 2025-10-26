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
vector<int> nrs, tmp;
ll res;


void Merge_Sort(const int left, const int right)
{
    if (left == right)
    {
        return;
    }

    const int mid = (left + right) >> 1;
    Merge_Sort(left, mid);
    Merge_Sort(mid + 1, right);
    int i = left, j = mid + 1;
    while (i <= mid && j <= right)
    {
        if (nrs[i] < nrs[j])
        {
            tmp.emplace_back(nrs[i++]);
        }
        else
        {
            res += mid - i + 1;
            tmp.emplace_back(nrs[j++]);
        }
    }
    // nrs[p] > nrs[j], i <= p <= mid, mid + 1 <= j <= right.
    while (i <= mid)
    {
        tmp.emplace_back(nrs[i++]);
    }
    // nrs[p] > nrs[i], j <= p <= right, left <= i <= mid.
    while (j <= right)
    {
        tmp.emplace_back(nrs[j++]);
    }

    for (int q = right; q >= left; --q, tmp.pop_back())
    {
        nrs[q] = tmp.back();
    }
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n;
    cin >> n;

    tmp.reserve(n), nrs.resize(n);
    for (auto &nr : nrs)
    {
        cin >> nr;
    }

    Merge_Sort(0, n - 1);
    cout << res;
}


// SegTree sol:
/*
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
#endif
#define cin ::cin
#define cout ::cout
int n;
vector<int> st;


inline int merge(const int info1, const int info2)
{
    return info1 + info2;
}


void modq(const int vidx, const int tl, const int tr, const int qpos)
{
    if (tl == tr)
    {
        ++st[vidx];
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
    st[vidx] = merge(st[2 * vidx], st[2 * vidx + 1]);
}


int sumq(const int vidx, const int tl, const int tr, const int ql, const int qr)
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
    return merge(sumq(2 * vidx, tl, tm, ql, min(tm, qr)), sumq(2 * vidx + 1, tm + 1, tr, max(tm + 1, ql), qr));
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> n;
    vector<int> perm(n);
    for (auto &nr : perm)
    {
        cin >> nr;
    }
    st.resize(4 * n);
    ll ans{};
    for (int i = n - 1; ~i; --i)
    {
        ans += sumq(1, 1, n, 1, perm[i] - 1);
        modq(1, 1, n, perm[i]);
    }
    cout << ans;
}
*/
