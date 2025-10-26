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

    int n;
    cin >> n;
    while (n--)
    {
        ll nr;
        cin >> nr;

        array<ll, 3> nrs{nr, nr + 1, nr + 2};
        for (int i{}, denom{6}; denom ^ 1; ++i)
        {
            if (nrs[i] % 2 == 0 && denom % 2 == 0)
            {
                nrs[i] /= 2;
                denom /= 2;
            }
            if (nrs[i] % 3 == 0 && denom % 3 == 0)
            {
                nrs[i] /= 3;
                denom /= 3;
            }
        }

        // Template argument of 'multiplies' functor doesn't actually matter ;p
        cout << accumulate(begin(nrs), end(nrs), 1ull, multiplies<int>()) << " ";
    }
}
