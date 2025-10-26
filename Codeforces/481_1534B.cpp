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

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        deque<int> nrs(n + 2);
        for (int i = 1; i <= n; ++i)
        {
            cin >> nrs[i];
        }

        deque<int> new_nrs{nrs};
        ll nr_ops{};
        for (int i = 1; i <= n; ++i)
        {
            if (nrs[i] > nrs[i - 1] && nrs[i] > nrs[i + 1])
            {
                nr_ops += abs(nrs[i] - (new_nrs[i] = max(nrs[i - 1], nrs[i + 1])));
            }
        }
        ll min_res{nr_ops};
        for (int i = 1; i <= n + 1; ++i)
        {
            min_res += abs(new_nrs[i] - new_nrs[i - 1]);
        }
        
        cout << min_res << "\n";
    }
}
