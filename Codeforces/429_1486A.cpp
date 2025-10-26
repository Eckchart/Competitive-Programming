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
        ll n;
        cin >> n;

        vector<ll> nrs(n);
        for (auto &nr : nrs)
        {
            cin >> nr;
        }

        nrs[1] += nrs[0];
        nrs[0] = 0;
        bool have_sol{true};
        for (int i = 1; i < n - 1; ++i)
        {
            if (nrs[i] < i)
            {
                have_sol = false;
                break;
            }

            nrs[i + 1] += nrs[i] - i;
            nrs[i] = i;
        }
        have_sol &= nrs[n - 1] >= n - 1;

        cout << (have_sol ? "Yes\n" : "No\n");
    }
}
