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

        ll tot_sum{};
        for (int i = 0; i < n; ++i)
        {
            int nr;
            cin >> nr;

            tot_sum += nr;
        }

        cout << (tot_sum % n) * (n - tot_sum % n) << '\n';
    }
}
