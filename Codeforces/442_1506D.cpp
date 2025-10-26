#include "bits/stdc++.h"
#include <cassert>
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

        vector<int> nrs(n);
        for (int &nr : nrs)
        {
            cin >> nr;
        }
        sort(begin(nrs), end(nrs));

        vector<ll> occs;
        ll tot_sum{};
        for (int i = 0; i < n; ++i)
        {
            int occ = 1;
            for ( ; i + 1 < n && nrs[i] == nrs[i + 1]; ++i, ++occ)
                ;
            tot_sum += occ;
            occs.emplace_back(occ);
        }
        sort(begin(occs), end(occs));

        if (occs.back() > tot_sum - occs.back())
        {
            cout << occs.back() - (tot_sum - occs.back()) << '\n';
        }
        else
        {
            cout << tot_sum % 2 << "\n";
        }
    }
}
