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
ifstream cin("compact.in");
ofstream cout("compact.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N, M;
    cin >> N >> M;
    vector<int> a(N), first_occ(M + 1, -1), last_occ(M + 1);
    for (int i = 0; i < N; ++i)
    {
        int nr;
        cin >> nr;
        a[i] = nr;
        if (first_occ[nr] == -1)
        {
            first_occ[nr] = i;
        }
        last_occ[nr] = i;
    }

    class ST
    {
    private:
        vector<int> segtree, vec;
        bool func;
        int INVALID;

    public:
        ST(const int st_size, const vector<int> &_occ_pos, const int _INVALID, const bool _func)
        {
            segtree.resize(4 * st_size);
            vec = _occ_pos;
            func = _func;
            INVALID = _INVALID;
        }
        inline int merge(const int info1, const int info2)
        {
            if (func == 0)
            {
                return min(info1, info2);
            }
            return max(info1, info2);
        }
        int build(const int vidx, const int tl, const int tr)
        {
            if (tl == tr)
            {
                return segtree[vidx] = vec[tl];
            }
            const int tm = (tl + tr) / 2;
            return segtree[vidx] = merge(build(2 * vidx, tl, tm), build(2 * vidx + 1, tm + 1, tr));
        }
        int get(const int vidx, const int tl, const int tr, const int ql, const int qr)
        {
            if (ql > qr)
            {
                return INVALID;
            }
            if (tie(tl, tr) == tie(ql, qr))
            {
                return segtree[vidx];
            }
            const int tm = (tl + tr) / 2;
            return merge(get(2 * vidx, tl, tm, ql, min(tm, qr)), get(2 * vidx + 1, tm + 1, tr, max(tm + 1, ql), qr));
        }
    };
    
    ST st_first_occ(M, first_occ, 2e9, 0);
    ST st_last_occ(M, last_occ, 0, 1);
    ST st_min_val(N - 1, a, 2e9, 0);
    ST st_max_val(N - 1, a, 0, 1);
    st_first_occ.build(1, 1, M), st_last_occ.build(1, 1, M);
    st_min_val.build(1, 0, N - 1), st_max_val.build(1, 0, N - 1);
    vector<int> ans;
    for (int beg = 0; beg < N; ++beg)
    {
        int cur_min_nr = a[beg], cur_max_nr = a[beg];
        int left = beg, right = beg;
        do
        {
            while (right ^ st_last_occ.get(1, 1, M, cur_min_nr, cur_max_nr))
            {
                right = st_last_occ.get(1, 1, M, cur_min_nr, cur_max_nr);
                cur_min_nr = st_min_val.get(1, 0, N - 1, left, right);
                cur_max_nr = st_max_val.get(1, 0, N - 1, left, right);
            }
            left = st_first_occ.get(1, 1, M, cur_min_nr, cur_max_nr);
            for ( ; !ans.empty() && left <= ans.back(); ans.pop_back())
            {
                cur_min_nr = min(cur_min_nr, a[ans.back()]);
                cur_max_nr = max(cur_max_nr, a[ans.back()]);
                left = st_first_occ.get(1, 1, M, cur_min_nr, cur_max_nr);
            }
        } while (right ^ st_last_occ.get(1, 1, M, cur_min_nr, cur_max_nr));
        ans.emplace_back(beg = right);
    }
    cout << ans.size() << "\n";
    for (const auto elem : ans)
    {
        cout << elem + 1 << " ";
    }
}

// "compact" (ONI 2019 XI-XII: Ziua 2, Problema 1).
