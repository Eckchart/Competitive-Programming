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
const int primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59};
// If lim = 10^18 (or < 10^18), then, in the 'get_nth_root()' function, for 'x' = 10^18, we'll
// actually be stuck in that first 'for' block forever, since the result of the 'fast_exp()'
// function will never be > 10^18. So we just do '2e18' instead, not a big difference or anything.
const ll lim = 2e18;


ll fast_exp(ll a, int b)
{
    ll res(1);
    while (b)
    {
        if (b & 1) 
        {
            // Overflow for 'res'.
            if (res > lim / a)
            {
                return lim;
            }
            res *= a;
        }
        // Overflow for 'a', and also for 'res', unless 'b' = 1.
        if (a > lim / a)
        {
            if (b == 1)
            {
                return res;
            }
            return lim;
        }
        a *= a;
        b >>= 1;
    }
    return res;
}


ll get_nth_root(const ll x, const int n)
{
    ll res = pow(x, 1.0 / n);
    for ( ; fast_exp(res, n) <= x; ++res)
        ;
    for ( ; fast_exp(res, n) > x; --res)
        ;
    return res;
}


// Returns the number of perfect powers in the interval [2, bound], such that the
// perfect powers are AT MOST (<=) a perfect 'UB_exp'th power (i.e. perfect
// ('UB_exp' + 1)th, ('UB_exp' + 2)th, etc., powers are *NOT* considered/counted).
// 'UB_exp' = upper bound exponent.
// T(N, e) = pi(log2(N)) * T(N^(1 / e), e - 1) ???
ll solve(const ll bound, const int UB_exp = *prev(end(primes)))
{
    if (bound == 0)
    {
        return 0;
    }
    
    ll res{};
    for (const int cur_exp : primes)
    {
        if (cur_exp > UB_exp)
        {
            break;
        }

        const ll root = get_nth_root(bound, cur_exp);

        if (root > 1)
        {
            // '- 1' because we do *NOT* want to count '1'.
            res += root - 1 - solve(root, cur_exp - 1);
        }
        else
        {
            break;
        }
    }
    return res;
}


int main()
{
    ifstream cin("puteri4.in");
    ofstream cout("puteri4.out");
// #define LOCAL
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
// #define LOCAL2
#ifdef LOCAL2
    const auto Start = chrono::high_resolution_clock::now();
#endif


    int T;
    cin >> T;
    while (T--)
    {
        ll X, Y;
        cin >> X >> Y;

        cout << (solve(Y) + 1) - (solve(X - 1) + (X > 1)) << "\n";
    }

    
#ifdef LOCAL2
    const auto End = chrono::high_resolution_clock::now();
    cerr << "TIME TAKEN: " << setprecision(9) << fixed << chrono::duration<ld>(End - Start).count() << "s.\n";
#endif
}
