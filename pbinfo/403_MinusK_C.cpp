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
ifstream cin("minusk.in");
ofstream cout("minusk.out");
const int M = 2011;


int main()
{
    int N, K;
    ::cin >> N >> K;
    // We do this so that the condition'll be that there are not more than (i.e. that there are less-than-or-equal-to)
    // K consecutive minuses in a valid string, instead of K - 1.
    --K;

    // dp1[i] = number of valid strings ending with a plus;
    // dp2[i] = number of valid strings ending with a minus.
    // Recurrence formula for dp1 is quite obvious, and the recurrence formula for dp2 comes from:
    // dp2[i] = dp1[i - 1] + dp1[i - 2] + ... + dp1[i - K] = (dp1[i - 1]) + (dp2[i - 1] - dp1[i - 1 - K]).
    vector<int> dp1(N + 1), dp2(N + 1);  // dp2[0] = 0 (not very hard to see :D)
    dp1[0] = 1;  // Prepend *ANY* valid sequence with fictitious '+' (it makes the dp more logical and stuff!).
    for (int i = 1; i <= N; ++i)
    {
        dp2[i] = (dp1[i - 1] + dp2[i - 1] - (i - 1 - K >= 0 ? dp1[i - 1 - K] : 0) + M) % M;
        dp1[i] = (dp1[i - 1] + dp2[i - 1]) % M;
    }

    ::cout << (dp1[N] + dp2[N]) % M;
}
