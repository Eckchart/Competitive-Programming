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
const int M = 998244353;


inline ll get_gcd(ll a, ll b)
{
    return b ? get_gcd(b, a % b) : a;
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n;
    cin >> n;

    auto get_nth_root = [](const ll x, const int n) -> int
    {
        auto get_exp = [&](const int nr, int n) -> ll
        {
            ll res{1};
            for ( ; n--; res *= nr)
                ;
            return res;
        };
        
        int root = pow(x, 1.0 / n);
        for ( ; get_exp(root, n) < x; ++root)
            ;
        for ( ; get_exp(root, n) > x; --root)
            ;
        if (get_exp(root, n) ^ x)  // 'if (get_exp(root, n) != x)', basically.
        {
            return -1;
        }
        return root;
    };

    map<ll, int> nrs;
    while (n--)
    {
        ll nr;
        cin >> nr;

        ++nrs[nr];
    }

    map<ll, int> occ;
    vector<bool> was_counted(nrs.size());
    for (auto it = begin(nrs); it != end(nrs); ++it)
    {
        static int i{};
        bool found_pf{false};
        for (int exp = 4; exp >= 2 && !found_pf; --exp)
        {
            const ll cur_root = get_nth_root(it->first, exp);
            if (cur_root ^ -1)
            {
                found_pf = true;
                occ[cur_root] += exp * it->second;
            }
        }
        was_counted[i++] = found_pf;
    }
    for (auto it1 = begin(nrs); next(it1) != end(nrs); ++it1)
    {
        static int i{};
        int j{i + 1};
        for (auto it2 = next(it1); it2 != end(nrs); ++it2)
        {
            const ll nr1{it1->first}, nr2{it2->first};
            const ll gcd = get_gcd(nr1, nr2);
            if (gcd ^ 1)
            {
                if (!was_counted[i])
                {
                    occ[gcd] += it1->second, occ[nr1 / gcd] += it1->second;
                    was_counted[i] = true;
                }
                if (!was_counted[j])
                {
                    occ[gcd] += it2->second, occ[nr2 / gcd] += it2->second;
                    was_counted[j] = true;
                }
            }
            ++j;
        }
        ++i;
    }

    auto mod = [](const ll a) -> ll
    {
        return a % M;
    };

    ll res{1};
    for (const auto &nr : nrs)
    {
        static int i{};
        if (was_counted[i++])
        {
            continue;
        }
        
        res = mod(res * (nr.second + 1) * (nr.second + 1));
    }
    for (const auto &elem : occ)
    {
        res = mod(res * (elem.second + 1));
    }

    cout << res;
}
