// ONI SOLUTION:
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
const ll lim = 2e18;


ll fast_exp(ll a, int b)
{
    if (a == 0)
    {
        return 0;
    }
    ll res{1};
    while (b)
    {
        if (b & 1)
        {
            if (res > lim / a)
            {
                return lim;
            }
            res *= a;
        }
        b /= 2;
        if (a > lim / a)
        {
            if (b)
            {
                return lim;
            }
            return res;
        }
        a *= a;
    }
    return res;
}


ll get_nth_root(const ll nr, const int n)
{
    ll res = pow(nr, 1.0 / n);
    for ( ; fast_exp(res, n) <= nr; ++res)
        ;
    for ( ; fast_exp(res, n) > nr; --res)
        ;
    return res;
}


ll solve(const ll UB, const int max_exp = *prev(end(primes)))
{
    ll res{};
    for (const int prime : primes)
    {
        if (prime > max_exp)
        {
            break;
        }
        const ll cur_root = get_nth_root(UB, prime);
        if (cur_root > 1)
        {
            res += (cur_root - 1) - solve(cur_root, prime - 1);
        }
        else  // The solution TLEs without this (on any C++ version), lul.
        {
            break;
        }
    }
    return res;
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);
// #define LOCAL
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif

    int Q;
    cin >> Q;
    while (Q--)
    {
        ll L, R;
        cin >> L >> R;

        cout << (solve(R) + 1) - (solve(L - 1) + (L - 1 >= 1)) << "\n";
    }
}


/*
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
const int primes[] = {5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59};


int main()
{
    cin.tie(0)->sync_with_stdio(0);
// #define LOCAL
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif

    auto fast_exp = [](ll a, int b) -> ll
    {
        static const ll lim = 2e18;
        if (a == 0)
        {
            return 0;
        }
        ll res{1};
        while (b)
        {
            if (b & 1)
            {
                if (res > lim / a)
                {
                    return lim;
                }
                res *= a;
            }
            b /= 2;
            if (a > lim / a)
            {
                if (b)
                {
                    return lim;
                }
                return res;
            }
            a *= a;
        }
        return res;
    };

    auto get_nth_root = [&](const ll nr, const int n) -> ll
    {
        ll res = pow(nr, 1.0 / n);
        for ( ; fast_exp(res, n) <= nr; ++res)
            ;
        for ( ; fast_exp(res, n) > nr; --res)
            ;
        return res;
    };

    vector<ll> perf_pows;
    perf_pows.reserve(5 * fast_exp(10, 3));
    auto precalc = [&](const ll MAX_NR) -> void
    {
        for (const int prime : primes)
        {
            for (int nr = 2; fast_exp(nr, prime) <= MAX_NR; ++nr)
            {
                const ll cur_pow = fast_exp(nr, prime);
                const ll cur_pow_sqrt = get_nth_root(cur_pow, 2);
                const ll cur_pow_cbrt = get_nth_root(cur_pow, 3);
                if (cur_pow_sqrt * cur_pow_sqrt != cur_pow && cur_pow_cbrt * cur_pow_cbrt * cur_pow_cbrt != cur_pow)
                {
                    // 'cur_pow' is *NOT* a perfect square or cube (which we've *ALREADY* counted).
                    perf_pows.emplace_back(cur_pow);
                }
            }
        }
        sort(begin(perf_pows), end(perf_pows));
        perf_pows.erase(unique(begin(perf_pows), end(perf_pows)), end(perf_pows));
    };
    precalc(1e18);

    auto solve = [&](const ll bound) -> ll
    {
        ll ans{get_nth_root(bound, 2) + get_nth_root(bound, 3) - get_nth_root(bound, 6)};
        ans += upper_bound(begin(perf_pows), end(perf_pows), bound) - begin(perf_pows);
        return ans;
    };

    int Q;
    cin >> Q;
    while (Q--)
    {
        ll L, R;
        cin >> L >> R;

        cout << solve(R) - solve(L - 1) << "\n";
    }
}
*/
