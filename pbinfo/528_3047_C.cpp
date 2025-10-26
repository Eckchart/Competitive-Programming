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
ifstream cin("fibofrac.in");
ofstream cout("fibofrac.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N;
    cin >> N;
    vector<ll> pref_phi(N + 1);
    iota(begin(pref_phi), end(pref_phi), 0);
    for (int i = 2; i <= N; ++i)
    {
        if (pref_phi[i] == i)
        {
            for (int j = i; j <= N; j += i)
            {
                pref_phi[j] -= pref_phi[j] / i;
            }
        }
        pref_phi[i] += pref_phi[i - 1];
    }
    // N >= 1 - the case (m, n) = (1, 1) is invalid;
    // N >= 2 - the case (m, n) = (1, 2) is invalid;
    // N / 2  - when we added 'pref_phi[N / 2]', we also added cases of the form (1, j), 1 <= j <= N / 2, which
    // we'd *already* added with 'pref_phi[N]', so we need to subtract those;
    // (N - 1) / 2 - cases of the form (2, 2k + 1), 1 <= k < (N - 1) / 2 are the same as cases of the form
    // (1, 2k + 1), 1 <= k < (N - 1) / 2 (which we already counted with 'pref_phi[N]'), so we need to subtract 
    // the former cases; The case (2, 1) (which basically makes no sense anyway, since phi(1) *doesn't* count
    // the pair (1, 2) bcz 2 > 1) gets ignored (so basically this counts all odd nrs. <= N, besides 1).
    cout << pref_phi[N] + pref_phi[N / 2] - (N >= 1) - (N >= 2) - N / 2 - ((N - 1) / 2);
}

// Key idea: the identity 'gcd(F(M), F(N)) = F(gcd(M, N))'.
