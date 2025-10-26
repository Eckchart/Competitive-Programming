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
        int n;
        cin >> n;

        vector<int> nrs(n);
        for (int &nr : nrs)
        {
            cin >> nr;
        }

        int res{};
        for (int i = 0; i < n - 1; ++i)
        {
            int a = min(nrs[i], nrs[i + 1]), b = max(nrs[i], nrs[i + 1]);
            for ( ; 2 * a < b; a *= 2, ++res)
                ;
        }

        cout << res << "\n";
    }
}
