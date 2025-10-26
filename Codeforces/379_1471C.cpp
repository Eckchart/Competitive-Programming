#include <bits/stdc++.h>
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
        int n, m;
        cin >> n >> m;

        vector<int> idxs(n + 1), presents(m + 1);
        for (int i = 1; i <= n; ++i)
        {
            cin >> idxs[i];
        }
        for (int i = 1; i <= m; ++i)
        {
            cin >> presents[i];
        }

        sort(begin(idxs) + 1, end(idxs), greater<int>());
        ll res{};
        int idx_cur_present{1}, cur_idx_of_idxs{1};
        for ( ; idx_cur_present <= m && cur_idx_of_idxs <= n; ++cur_idx_of_idxs, ++idx_cur_present)
        {
            if (idx_cur_present > idxs[cur_idx_of_idxs])
            {
                break;
            }

            res += presents[idx_cur_present];
        }
        for ( ; cur_idx_of_idxs <= n; ++cur_idx_of_idxs)
        {
            res += presents[idxs[cur_idx_of_idxs]];
        }

        cout << res << "\n";
    }
}
