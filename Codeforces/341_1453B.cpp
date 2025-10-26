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

        ll res = abs(nrs[n - 1] - nrs[n - 2]);
        int nr_decr_ops = max(abs(nrs[1] - nrs[0]), abs(nrs[n - 1] - nrs[n - 2]));
        for (int i = 1; i < n - 1; ++i)
        {
            res += abs(nrs[i] - nrs[i - 1]);
            nr_decr_ops = max(nr_decr_ops, abs(nrs[i] - nrs[i - 1]) + abs(nrs[i + 1] - nrs[i]) - abs(nrs[i + 1] - nrs[i - 1]));
        }
        res -= nr_decr_ops;

        cout << res << "\n";
    }
}
