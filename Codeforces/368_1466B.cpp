#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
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

        vector<int> nrs(n), occ(2 * n + 1);
        for (int &nr : nrs)
        {
            cin >> nr;

            ++occ[nr];
        }

        for (int i = n - 1; ~i; --i)
        {
            if (occ[nrs[i] + 1] == 0)
            {
                --occ[nrs[i]++];
                ++occ[nrs[i]];
            }
        }

        int res{};
        for (const int nr : nrs)
        {
            if (occ[nr])
            {
                ++res;
                occ[nr] = 0;
            }
        }

        cout << res << "\n";
    }
}
