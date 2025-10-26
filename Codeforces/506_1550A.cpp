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
        int s;
        cin >> s;

        int cur_nr, res;
        for (cur_nr = 1, res = 0; s > 0; ++res, cur_nr += 2)
        {
            s -= cur_nr;
        }
        cout << res << "\n";
    }
}
