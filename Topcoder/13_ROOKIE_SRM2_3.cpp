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


ll comb(const int n, const int k)
{
    ll res{1};

    // Arrangements of 'n' choose 'k' (= n! / (n - k)!).
    for (int cur_num_nr = n; cur_num_nr > n - k; --cur_num_nr)
    {
        res *= cur_num_nr;
    }
    // Divide by the number of different subsets of size 'k', their
    // only difference being the order of the elements (= k!).
    for (int cur_denom_nr = {2}; cur_denom_nr <= k; ++cur_denom_nr)
    {
        res /= cur_denom_nr;
    }

    return res;
}


class MarbleDrawGame
{
public:
    double winningChance(vector<int> marbles)
    {
        const int tot_nr_marbles = accumulate(begin(marbles), end(marbles), 0);

        ll nr_favourable_cases{};
        for (const int nr_cur_marbles : marbles)
        {
            for (int nr_picked{5}; nr_picked <= min(nr_cur_marbles, 9); ++nr_picked)
            {
                nr_favourable_cases += comb(nr_cur_marbles, nr_picked) * comb(tot_nr_marbles - nr_cur_marbles, 9 - nr_picked);
            }
        }

        const ll nr_tot_cases = comb(tot_nr_marbles, 9);
        return (double)nr_favourable_cases / nr_tot_cases;
    }
};
