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
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<int> nrs(n), occ(101);
        for (int &nr : nrs)
        {
            cin >> nr;

            ++occ[nr];
        }
        
        int res_idx{};
        for (int i = 0; i < n && !res_idx; ++i)
        {
            if (occ[nrs[i]] == 1)
            {
                res_idx = i + 1;
            }
        }

        cout << res_idx << "\n";
    }
}
