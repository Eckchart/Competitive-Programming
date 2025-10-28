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


int main()
{
    cin.tie(0)->sync_with_stdio(false);
    
    // mi2 = modular multiplicative inverse of 2, modulo 'M' (= 998244353).
    const int M = 998244353, mi2 = 499122177;

    int N;
    cin >> N;
    vector<int> nrs(N);
    for (auto &nr : nrs)
    {
        cin >> nr;
    }
    vector<int> sorted_idxs(N);
    iota(begin(sorted_idxs), end(sorted_idxs), 0);
    stable_sort(begin(sorted_idxs), end(sorted_idxs), [&](const int idx1, const int idx2)
    {
        return nrs[idx1] < nrs[idx2];
    });

    // pow2_mi[i] = modular multiplicative inverse of 2^i, modulo 'M' (= 998244353).
    vector<int> pow2_mi(N, 1), pow2(N, 1);
    for (int i = 1; i < N; ++i)
    {
        pow2_mi[i] = ((ll)pow2_mi[i - 1] * mi2) % M;
        pow2[i] = (2 * pow2[i - 1]) % M;
    }

    auto merge = [&](const int info1, const int info2) -> int
    {
        return info1 + info2 - M * (info1 + info2 >= M);
    };

    vector<int> st(4 * N);
    auto update = [&](auto &self, const int vidx, const int tl, const int tr, const int qpos) -> void
    {
        if (tl == tr)
        {
            st[vidx] = pow2_mi[qpos];
            return;
        }
        const int tm = (tl + tr) / 2;
        if (qpos <= tm)
        {
            self(self, 2 * vidx, tl, tm, qpos);
        }
        else
        {
            self(self, 2 * vidx + 1, tm + 1, tr, qpos);
        }
        st[vidx] = merge(st[2 * vidx], st[2 * vidx + 1]);
    };

    auto sumq = [&](auto &self, const int vidx, const int tl, const int tr, const int ql, const int qr) -> int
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
        return merge(self(self, 2 * vidx, tl, tm, ql, min(tm, qr)), self(self, 2 * vidx + 1, tm + 1, tr, max(tm + 1, ql), qr));
    };

    int ans{};
    for (const int j : sorted_idxs)
    {
        // Notice how there's no difference between 'sumq(sumq, 1, 0, N - 1, 0, j)' and
        // 'sumq(sumq, 1, 0, N - 1, 0, j - 1)' (well, we would also immediately resolve
        // the fact that ql > qr in the function, in the latter case, but still).
        ans = merge(ans, ((ll)pow2[max(0, j - 1)] * sumq(sumq, 1, 0, N - 1, 0, j)) % M);
        update(update, 1, 0, N - 1, j);
    }
    cout << ans;
}
