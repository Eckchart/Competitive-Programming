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

        vector<int> nrs(n);
        for (auto &nr : nrs)
        {
            cin >> nr;
        }
        
        const int max_elem_pos = max_element(begin(nrs), end(nrs)) - begin(nrs);
        const int min_elem_pos = min_element(begin(nrs), end(nrs)) - begin(nrs);
        int ans = 2e9;
        // bigger, lower
        ans = min(ans, max_elem_pos + 1 + (n - min_elem_pos) * (max_elem_pos < min_elem_pos));
        ans = min(ans, n - max_elem_pos + (min_elem_pos + 1) * (max_elem_pos > min_elem_pos));
        
        // lower, bigger
        ans = min(ans, min_elem_pos + 1 + (n - max_elem_pos) * (min_elem_pos < max_elem_pos));
        ans = min(ans, n - min_elem_pos + (max_elem_pos + 1) * (min_elem_pos > max_elem_pos));

        cout << ans << "\n";
    }
}
