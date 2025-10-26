#include <bits/stdc++.h>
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

        vector<int> pref(n);
        partial_sum(begin(nrs), end(nrs), begin(pref));
        int min_nr_ops = 2e9;
        for (int i = 0; i < n; ++i)
        {
            int last = i, j = i, cur_nr_ops = i;
            while (last != n - 1)
            {
                for (; j < n && pref[j] - pref[last] != pref[i]; ++j)
                    ;
                if (j == n)
                {
                    break;
                }
                cur_nr_ops += j - last - 1;
                last = j;
            }

            if (last == n - 1)
            {
                min_nr_ops = min(min_nr_ops, cur_nr_ops);
            }
        }

        cout << min_nr_ops << "\n";
    }
}
