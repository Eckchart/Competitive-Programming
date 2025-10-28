#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ifstream cin("mafia.in");
    ofstream cout("mafia.out");
    cout.precision(7);
    cout.flags(ios::fixed);
    
    int T;
    cin >> T;

    while (T--)
    {
        int N, M, X;
        cin >> N >> M >> X;

        ll freqs_X, tot_freqs{};
        for (int nr = 1; nr <= N; ++nr)
        {
            int freq;
            cin >> freq;

            tot_freqs += freq;
            if (nr == X)
            {
                freqs_X = freq;
            }
        }

        if (M > tot_freqs - freqs_X)
        {
            cout << 1. << "\n";
            continue;
        }

        auto get_arrangements_vec = [](const ll n, const ll k) -> pair<int, vector<ll>>
        {
            vector<ll> res_vec;
            for (ll nr = n; nr > n - k; --nr)
            {
                res_vec.emplace_back(nr);
            }
            return {k, res_vec};
        };

        vector<ll> num, denom;
        int len_num, len_denom;
        tie(len_num, num) = get_arrangements_vec(tot_freqs - M, freqs_X);
        tie(len_denom, denom) = get_arrangements_vec(tot_freqs, freqs_X + 1);
            /* assert(len_num <= len_denom); */

        double res{1};
        int i;
        for (i = 0; i < len_num; ++i)
        {
            res *= (double)num[i] / denom[i];
        }
        for ( ; i < len_denom; ++i)
        {
            res /= denom[i];
        }

        cout << (freqs_X - tot_freqs) * res + 1 << "\n";
    }
}
