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

        vector<int> a(n);
        for (int &nr : a)
        {
            cin >> nr;
        }
        vector<int> b(n);
        for (int &nr : b)
        {
            cin >> nr;
        }

        vector<int> nrs[2];
        for (int i : {0, 1})
        {
            nrs[i].reserve(n);
        }
        for (int i = 0; i < n; ++i)
        {
            nrs[b[i] - 1].emplace_back(a[i]);
        }
        const int len1 = nrs[0].size(), len2 = nrs[1].size();
        for (int i : {0, 1})
        {
            sort(nrs[i].rbegin(), nrs[i].rend());
        }

        vector<ll> pref2(len2);
        for (int i = 0; i < len2; ++i)
        {
            pref2[i] = i == 0 ? nrs[1].front() : pref2[i - 1] + nrs[1][i];
        }

        ll cur_pref1{};
        int res = 2e9;
        for (int i = 0; i < len1; ++i)
        {
            // Check if optimal ans. is composed only of 1's.
            if ((cur_pref1 += nrs[0][i]) >= m)
            {
                res = min(res, i + 1);
            }

            // Check if optimal ans. is composed of both 1's and 2's.
            const auto opt_pos_both = lower_bound(begin(pref2), end(pref2), m - cur_pref1);
            if (opt_pos_both != end(pref2))
            {
                res = min(res, (i + 1) + 2 * int(opt_pos_both - begin(pref2) + 1));
            }
        }
        // Check if optimal ans. is composed only of 2's.
        const auto opt_pos2 = lower_bound(begin(pref2), end(pref2), m);
        if (opt_pos2 != end(pref2))
        {
            res = min(res, 2 * int(opt_pos2 - begin(pref2) + 1));
        }

        cout << (res == 2e9 ? -1 : res) << "\n";
    }
}
