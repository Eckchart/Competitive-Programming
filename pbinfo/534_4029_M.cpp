#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N;
    cin >> N;
    const int M = 1e9 + 7;

    auto fast_exp = [&](ll a, int b) -> ll
    {
        ll ans{1};
        for ( ; b; a = (a * a) % M, b >>= 1)
        {
            if (b & 1)
            {
                ans = (ans * a) % M;
            }
        }
        return ans;
    };

    cout << (fast_exp(2, N) - 1 + M) % M << " " << ((fast_exp(2, N + 1) - N - 2) % M + M) % M;
}
