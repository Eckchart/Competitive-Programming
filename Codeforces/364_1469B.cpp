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

        vector<int> nrs1(n);
        for (int &nr : nrs1)
        {
            cin >> nr;
        }

        int m;
        cin >> m;

        vector<int> nrs2(m);
        for (int &nr : nrs2)
        {
            cin >> nr;
        }

        partial_sum(begin(nrs1), end(nrs1), begin(nrs1));
        partial_sum(begin(nrs2), end(nrs2), begin(nrs2));
        int res{};
        res = max({res, *max_element(begin(nrs1), end(nrs1)), *max_element(begin(nrs2), end(nrs2))});
        res = max(res, *max_element(begin(nrs1), end(nrs1)) + *max_element(begin(nrs2), end(nrs2)));
        cout << res << "\n";
    }
}
