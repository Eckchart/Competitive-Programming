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

    int n, q, k;
    cin >> n >> q >> k;

    vector<int> nrs(n + 2);
    nrs.back() = k + 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> nrs[i];
    }

    vector<ll> pref_res(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        pref_res[i] = pref_res[i - 1] + (nrs[i + 1] - nrs[i - 1] - 2);
    }

    while (q--)
    {
        int l, r;
        cin >> l >> r;

        // res = pref_res[r] - pref_res[l - 1] - (nrs[l + 1] - nrs[l - 1] - 2) + (nrs[l + 1] - 2) - (nrs[r + 1] - nrs[r - 1] - 2) + (k + 1 - nrs[r - 1] - 2).
        const ll res = pref_res[r] - pref_res[l - 1] + nrs[l - 1] + (k + 1 - nrs[r + 1]);
        cout << res << "\n";
    }
}
