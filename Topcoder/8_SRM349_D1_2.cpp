#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_NR_SIDES = 32, MAX_ELEM = 32;


class DiceGames
{
public:
    ll countFormations(vector<int> sides)
    {
        int nr_elems = sides.size();

        sort(begin(sides), end(sides), greater<int>());
        ll cur_suff = sides[0], dp[MAX_NR_SIDES][MAX_ELEM + 1];
        fill(begin(dp[0]) + 1, begin(dp[0]) + sides.front() + 1, 1);
        for (int p = 1; p < nr_elems; ++p)
        {
            ll next_suff = 0;
            for (int cur_nr = 1; cur_nr <= sides[p]; ++cur_nr)
            {
                next_suff += dp[p][cur_nr] = cur_suff;
                cur_suff -= dp[p - 1][cur_nr];
            }
            cur_suff = next_suff;
        }

        return accumulate(begin(dp[nr_elems - 1]) + 1, begin(dp[nr_elems - 1]) + sides.back() + 1, 0ll);
    }
};
