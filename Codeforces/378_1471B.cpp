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
        int n, x;
        cin >> n >> x;

        vector<int> nrs(n);
        for (int i = 0; i < n; ++i)
        {
            cin >> nrs[i];
        }

        ll res{};
        // .first = the number itself;
        // .second = the index of the number (in the 'nrs' array).
        pi min_nr_divisions{2e9, -1};
        for (int i = 0; i < n; ++i)
        {
            int aux{nrs[i]}, cur_nr_divisions{};
            while (aux % x == 0)
            {
                aux /= x;
                ++cur_nr_divisions;
            }
            if (cur_nr_divisions < min_nr_divisions.first)
            {
                min_nr_divisions = {cur_nr_divisions, i};
            }
        }

        for (int i = 0; i < n; ++i)
        {
            const int nr_times_added = 1 + min_nr_divisions.first + (i < min_nr_divisions.second);
            res += (ll)nrs[i] * nr_times_added;
        }

        cout << res << "\n";
    }
}
