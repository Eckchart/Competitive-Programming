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
const int M = 1e9 + 7;
// Precalculate (0 * 10^6)!, (1 * 10^6)!, (2 * 10^6)!, ..., (9 * 10^6)!, so that we may calculate n! (n <= 10^7) in at most 10^6
// iterations, so that it may fit into the fucking TL (of .1 s). IDK what the official solution's approach is about, but it seems
// to be doing n / 2 = 5 * 10^6 total operations, based on the parity of n, and is thus slower than my approach; anyway, the TL
// is fucking bullshit.
const int mod_facs[]{1, 641102369, 578095319, 5832229, 259081142, 974067448, 316220877, 690120224, 251368199, 980250487};


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n;
    cin >> n;

    for (int i = 0; i < 10; ++i)
    {
        if (i * 1e6 <= n && n <= (i + 1) * 1e6)
        {
            ll res = mod_facs[i];
            for (int j = i * 1e6 + 1; j <= n + 1; ++j)
            {
                res = (res * j) % M;
            }
            res = (res * (n + 1) - 1) % M;

            cout << res;
            return 0;
        }
    }
}
