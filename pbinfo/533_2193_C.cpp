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
ifstream cin("100m.in");
ofstream cout("100m.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N;
    cin >> N;
    vector<vector<ll>> S(2, vector<ll>(N + 1));
    S[1][1] = 1;
    const int M = 666013;
    for (int i = 2; i <= N; ++i)
    {
        S[i & 1][i] = 1;
        for (int j = 1; j < i; ++j)
        {
            S[i & 1][j] = (S[(i - 1) & 1][j - 1] + j * S[(i - 1) & 1][j]) % M;
        }
    }
    ll ans{}, fact{1};
    for (int i = 1; i <= N; ++i)
    {
        fact = (fact * i) % M;
        ans = (ans + fact * S[N & 1][i]) % M;
    }
    cout << ans;
}

// Answer: nth ordered Bell number;