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


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n;
    cin >> n;
    vector<vector<int>> poss(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        static int nr;
        cin >> nr;
        poss[nr].emplace_back(i);
    }

    vector<int> cand_res;
    int cand_res_len{}, cur_nr{};
    while (true)
    {
        for ( ; cur_nr >= 3 && poss[cur_nr].empty(); cur_nr -= 3)
            ;
        // Or 'if (cur_nr == 0)'.
        if (poss[cur_nr].empty())
        {
            cout << "Impossible";
            return 0;
        }
        for ( ; !poss[cur_nr].empty(); cur_nr++)
        {
                /* assert(!poss[cur_nr].empty()); */
            cand_res.emplace_back(poss[cur_nr].back());
            ++cand_res_len;
            poss[cur_nr].pop_back();
        }
        if (cand_res_len == n)
        {
            cout << "Possible\n";
            for (const int nr : cand_res)
            {
                cout << nr << " ";
            }
            return 0;
        }
    }
}
