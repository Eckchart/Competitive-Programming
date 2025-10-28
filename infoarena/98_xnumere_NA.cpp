// sol3 (O(M + log(M) + X * log(N))) [100p]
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
#else
ifstream cin("xnumere.in");
ofstream cout("xnumere.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    ll K, X, N;
    cin >> K >> X >> N;
    const int M = 666013;

    auto fast_exp = [&](ll a, ll b) -> ll
    {
        ll ans{1};
        while (b)
        {
            if (b & 1)
            {
                ans = (ans * a) % M;
            }
            a = (a * a) % M;
            b >>= 1;
        }
        return ans;
    };
    
    vector<ll> fac(M, 1);
    for (int i = 1; i < M; ++i)
    {
        fac[i] = (fac[i - 1] * i) % M;
    }
    vector<ll> mod_inv_fac(M);
    mod_inv_fac[M - 1] = fast_exp(fac[M - 1], M - 2);
    for (int i = M - 2; ~i; --i)
    {
        mod_inv_fac[i] = (mod_inv_fac[i + 1] * (i + 1)) % M;
    }

    auto C = [&](const ll n, const ll k) -> ll
    {
        return ((fac[n % M] * mod_inv_fac[k % M]) % M * mod_inv_fac[(n - k) % M]) % M;
    };

    ll ans = (C(K, X) * fac[X]) % M, stirling = 0;
    for (int i = 0; i <= X; ++i)
    {
        if (i & 1)
        {
            stirling = (stirling - ((C(X, i) * fast_exp(X - i, N)) % M) + M) % M;
        }
        else
        {
            stirling = (stirling + C(X, i) * fast_exp(X - i, N)) % M;
        }
    }
    stirling = (stirling * mod_inv_fac[X]) % M;
    ans = (ans * stirling) % M;
    cout << ans;
}

// Answer: S(N, X) * A(K, X).


/*
// sol2 (O(M + log(M) + X * (log(N) + X)) = O(M + log(M) + X^2 + X * log(N))) [85p]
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
#else
ifstream cin("xnumere.in");
ofstream cout("xnumere.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    ll K, X, N;
    cin >> K >> X >> N;
    const int M = 666013;

    auto fast_exp = [&](ll a, ll b) -> ll
    {
        ll ans{1};
        while (b)
        {
            if (b & 1)
            {
                ans = (ans * a) % M;
            }
            a = (a * a) % M;
            b >>= 1;
        }
        return ans;
    };
    
    vector<ll> fac(M, 1);
    for (int i = 1; i < M; ++i)
    {
        fac[i] = (fac[i - 1] * i) % M;
    }
    vector<ll> mod_inv_fac(M);
    mod_inv_fac[M - 1] = fast_exp(fac[M - 1], M - 2);
    for (int i = M - 2; ~i; --i)
    {
        mod_inv_fac[i] = (mod_inv_fac[i + 1] * (i + 1)) % M;
    }

    auto C = [&](const ll n, const ll k) -> ll
    {
        if (n >= M || n - k >= M)
        {
            return 0;
        }
        return ((fac[n] * mod_inv_fac[k]) % M * mod_inv_fac[n - k]) % M;
    };
     
    vector<ll> dp(X + 1);
    for (int i = 1; i <= X; ++i)
    {
        dp[i] = fast_exp(i, N);
        for (int j = 1; j < i; ++j)
        {
            dp[i] = (dp[i] - ((dp[j] * C(i, j)) % M) + M) % M;
        }
    }
    cout << (dp[X] * C(K, X)) % M;
}

// Actually a pretty straightforward solution, but kinda hard to come up with
// if you're not that experienced with dp, I guess.
*/


/*
// sol1 (O(N * X) = O(N * K), since X <= K) [30p, but 60p with matrix exponentiation, but I find the solution
// pretty difficult to understand (not to mention completely unintuitive (at a glance, at least))]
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
#else
ifstream cin("xnumere.in");
ofstream cout("xnumere.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    ll K, X, N;
    cin >> K >> X >> N;
    const int M = 666013;
    // dp[i][j] = nr. of seqs. of 'i' nrs. from 1 to K, having exactly 'j' distinct nrs.
    vector<vector<ll>> dp(N + 1, vector<ll>(X + 1));
    dp[0][0] = 1;
    for (int i = 1; i <= N; ++i)
    {
        for (int j = 1; j <= min((ll)i, X); ++j)
        {
            // Here, we keep the nr. of distinct numbers in the sequence (of which there are 'j'),
            // so we have 'j' possibilities for the next nr. in the sequence (i.e. we can select
            // one of the 'j' distinct nrs. in the sequence).
            dp[i][j] = (dp[i - 1][j] * j) % M;

            // Here, we add a new distinct number in the sequence (i.e. *DIFFERENT* from any previous
            // number in the sequence). Since the numbers range from 1 to K and since the sequence had
            // 'j - 1' distinct numbers, it results that there are 'K - (j - 1)' = 'K - j + 1' possibilities
            // to select a new distinct number.
            dp[i][j] = (dp[i][j] + dp[i - 1][j - 1] * (K - j + 1)) % M;
        }
    }
    cout << dp[N][X];
}

*/
