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


class PerfectPermutation
{
public:
    int reorder(vector<int> P)
    {
        const int n = P.size();
        vector<int> Q{P}, pos(n);
        for (int i = 0; i < n; ++i)
        {
            pos[P[i]] = i;
        }
        set<int> avail_idxs(begin(P), end(P));
        avail_idxs.erase(0);
        avail_idxs.erase(pos[0]);
        for (int nr = 0; !avail_idxs.empty(); nr = Q[nr])
        {
            if (Q[nr] == 0)
            {
                const int idx1 = nr, idx2 = *begin(avail_idxs);
                const int nr1 = 0, nr2 = Q[idx2];

                tie(Q[idx1], Q[idx2]) = tie(nr2, nr1);
                tie(pos[nr1], pos[nr2]) = tie(idx2, idx1);
            }
            avail_idxs.erase(nr);
        }
        int res_dif{};
        for (int i = 0; i < n; ++i)
        {
            res_dif += Q[i] != P[i];
        }
        return res_dif;
    }
} q;


vector<int> disp_child(const vector<int> perm)
{
    vector<int> child_perm(perm.size());
    cout << "0 ";
    for (int i = 1; i < perm.size(); ++i)
    {
        cout << (child_perm[i] = perm[child_perm[i - 1]]) << " ";
    }
    // cout << "\n";
    return move(child_perm);
}


// 0 -> 2 -> 3 -> 4 -> 1
