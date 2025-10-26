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

    ll N;
    int M;
    cin >> N >> M;
    vector<ll> dp(M + 1);
    dp[1] = 1;
    if (M >= 2)
    {
        dp[2] = 1;
    }
    for (int i = 3; i <= M; ++i)
    {
        dp[i] = ((i - 1) * dp[i - 1] + (i - 2) * dp[i - 2]) % M;
    }
    ll fac{1};
    for (int i = 2; i <= min(N, (ll)M); ++i)
    {
        fac = (fac * i) % M;
    }

    auto fast_exp = [&](ll a, ll b) -> ll
    {
        ll res{1};
        while (b)
        {
            if (b & 1)
            {
                res = (res * a) % M;
            }
            a = (a * a) % M;
            b >>= 1;
        }
        return res;
    };
    
    cout << (fac - (dp[(N - 1) % M + 1] * fast_exp(-dp[M - 1], (N - 1) / M)) % M + M) % M;
}
