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
const int M = 998244353;


inline ll mod(const ll a)
{
    return a % M;
}


inline ll fast_exp(ll a, int b)
{
    ll res = 1;
    for (; b; b /= 2, a = mod(a * a))
    {
        if (b & 1)
        {
            res = mod(res * a);
        }
    }
    return res;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, S;
    cin >> N >> S;

    // From the formula: mod_inverse[i] = (-M * floor(M / i) * mod_inverse[M % i]) mod M.
    const ll mod_inverse2 = mod(M - M / 2);

    // dp[i][j] = sum of 2^(N - K) over all subsets of the first 'i + 1' elements of the array 'A', the
    // subsets having some size 'k_p', (i.e. over the subsets with size 0, size 1, size 2, ..., size 'k_p,
    // size 'k_(p + 1)', ..., etc.), where the elements of the subsets formed by these first 'i + 1' numbers
    // of the array sum to 'j'.
    vector<vector<ll>> dp(N, vector<ll>(S + 1));
    dp[0][0] = fast_exp(2, N);

    int nr;
    cin >> nr;
    // Careful... this one's quite nasty..
    if (nr <= S)
    {
        dp[0][nr] = mod(dp[0][0] * mod_inverse2);
    }
    for (int i = 1; i < N; ++i)
    {
        cin >> nr;

        for (int cur_sum = 0; cur_sum <= S; ++cur_sum)
        {
            dp[i][cur_sum] = dp[i - 1][cur_sum];
            if (cur_sum >= nr)
            {
                dp[i][cur_sum] = mod(dp[i][cur_sum] + mod(dp[i - 1][cur_sum - nr] * mod_inverse2));
            }
        }
    }

    cout << dp[N - 1][S];
};
