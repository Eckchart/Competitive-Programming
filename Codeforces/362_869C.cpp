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
const int MAX_NR_ISLANDS = 5e3, M = (119 << 23) + 1;  // '(119 << 23) + 1' = 998244353 :O
vector<ll> fact(MAX_NR_ISLANDS + 1), mod_inverse(MAX_NR_ISLANDS + 1), mod_inverse_fac(MAX_NR_ISLANDS + 1);


inline ll mod(const ll a)
{
    return (a % M + M) % M;
}


void precalc()
{
    fact[0] = 1;
    for (int i = 1; i <= MAX_NR_ISLANDS; ++i)
    {
        fact[i] = mod(i * fact[i - 1]);
    }
    
    mod_inverse[1] = 1;
    // See https://cp-algorithms.com/algebra/module-inverse.html.
    for (int i = 2; i <= MAX_NR_ISLANDS; ++i)
    {
        mod_inverse[i] = mod(-(M / i) * mod_inverse[M % i]);
    }

    mod_inverse_fac[0] = 1;
    for (int i = 1; i <= MAX_NR_ISLANDS; ++i)
    {
        // This is equivalent to the fact that '(q!)^(-1) = q^(-1) * [(q - 1)!]^(-1) (mod m)'.
        // This can be proved as follows:
        // Let (q!) * x = 1 (mod m) ('x' is the nr. we want to find); then x = (q!)^(-1) (mod m) =>
        // => x = q^(-1) * [(q - 1)!]^(-1) (mod m). Q.E.D.
        mod_inverse_fac[i] = mod(mod_inverse[i] * mod_inverse_fac[i - 1]);
    }
}


ll solve(const int x, const int y)
{
    ll res{};
    for (int k = 0; k <= x && k <= y; ++k)
    {
        ll cur_it_res = mod(mod(fact[x] * mod_inverse_fac[k]) * mod_inverse_fac[x - k]);
        cur_it_res = mod(cur_it_res * mod(fact[y] * mod_inverse_fac[y - k]));
        res = mod(res + cur_it_res);
    }
    return res;
}


int main()
{
    precalc();
    ios::sync_with_stdio(0);
    cin.tie(0);

    int a, b, c;
    cin >> a >> b >> c;

    ll res{1};
    res = mod(res * solve(a, b));
    res = mod(res * solve(a, c));
    res = mod(res * solve(b, c));

    cout << res;
}


// O(n) solution based on the following submission: https://codeforces.com/contest/869/submission/31091653.
