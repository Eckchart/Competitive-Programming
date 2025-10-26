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
const int MAX_OCC = 2e5, M = 1e9 + 7;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    // Precalculation + functions.
    
    auto mod = [](const ll a) -> ll
    {
        return a % M;
    };

    ll fac[MAX_OCC + 1]{1};
    for (int i = 1; i <= MAX_OCC; ++i)
    {
        fac[i] = mod(fac[i - 1] * i);
    }

    auto mod_inverse = [&](ll a, int b) -> ll
    {
        ll res{1};
        while (b)
        {
            if (b & 1)
            {
                res = mod(res * a);
            }
            a = mod(a * a);
            b >>= 1;
        }
        return res;
    };

    auto aranjamente = [&](const int n, const int k) -> ll
    {
        return mod(fac[n] * mod_inverse(fac[n - k], M - 2));
    };


    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        map<int, int> occ;
        vector<vector<int>> on_bit_cnt(n, vector<int>(30));
        for (int i = 0; i < n; ++i)
        {
            int nr;
            cin >> nr;

            ++occ[nr];
            const auto bit_nr = bitset<30>(nr);
            for (int j = 0; j < 30; ++j)
            {
                if (i) on_bit_cnt[i][j] += on_bit_cnt[i - 1][j];
                on_bit_cnt[i][j] += bit_nr[30 - 1 - j];
            }
        }

        ll res{1};
        for (const auto &nr : occ)
        {
            if (nr.second < 2)
            {
                continue;
            }

            const auto bit_nr = bitset<30>(nr.first);
            bool is_good{true};
            for (int j = 0; j < 30 && is_good; ++j)
            {
                if (bit_nr[30 - 1 - j])
                {
                    is_good &= on_bit_cnt[n - 1][j] == n;
                }
                else
                {
                    is_good &= on_bit_cnt[n - 1][j] < n - 1;
                }
            }
            if (!is_good)
            {
                continue;
            }
            
            res = mod(res * mod(aranjamente(nr.second, 2) * fac[n - 2]));
            break;
        }

        if (res == 1)
        {
            cout << "0\n";
        }
        else
        {
            cout << res << "\n";
        }
    }
}
