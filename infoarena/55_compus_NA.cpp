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


enum { MASS_CARBIN = 5, MASS_IXIGEN = 3, MASS_HYDRIGEN = 1 };


int main()
{
    ifstream cin("compus.in");
    ofstream cout("compus.out");

    int M;
    cin >> M;

    auto get_nr_mod2 = [](const int up_to, const bool mod2) -> int
    {
        if (mod2)
        {
            return (up_to + 1) / 2;
        }
        return up_to / 2 + 1;
    };

    int res{};
    for (int nr_carbins = 1; MASS_CARBIN * nr_carbins + MASS_IXIGEN + MASS_HYDRIGEN * 2 <= M; ++nr_carbins)
    {
        const int left_bound = max(1, M - 7 * nr_carbins - 2), right_bound = (M - 5 * nr_carbins - 2) / 3;
        // '&' has higher precedence than '^' ;d
        res += max(0, get_nr_mod2(right_bound, M & 1 ^ nr_carbins & 1) - get_nr_mod2(left_bound - 1, M & 1 ^ nr_carbins & 1));
    }

    cout << res;
}
