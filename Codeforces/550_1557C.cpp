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
// #define LOCAL


int main()
{
    cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif

    int t;
    cin >> t;
    while (t--)
    {
        ll n, k;
        cin >> n >> k;
        static const int M = 1e9 + 7;
        
        static auto fast_exp = [](ll a, ll b) -> ll
        {
            ll res{1};
            while (b)
            {
                if (b & 1)
                {
                    res = (res * a) % M;
                }
                a = (a * a) % M;
                b >>= 1;
            }
            return res;
        };

        if (n % 2 == 0)
        {
            ll sum_res{};
            for (int i = 0; i < k; ++i)
            {
                ll cur_val{1};
                cur_val = (cur_val * fast_exp(2, n * (k - 1 - i))) % M;         // to the right of cur. "column" of bits (of 'i').
                cur_val = (cur_val * fast_exp(fast_exp(2, n - 1) - 1, i)) % M;  // to the left of cur. "column" of bits (of 'i').
                sum_res = (sum_res + cur_val) % M;
            }
            cout << (fast_exp(fast_exp(2, n - 1) - 1, k) + sum_res) % M << '\n';
        }
        else
        {
            cout << fast_exp(fast_exp(2, n - 1) + 1, k) << "\n";
        }
    }
}


// Very helpful comment: https://codeforces.com/blog/entry/93703?#comment-827127 (maybe also take a look at
// https://codeforces.com/blog/entry/93703?#comment-827127, something to remember when calculating fractions
// using modular arithmetic!).
