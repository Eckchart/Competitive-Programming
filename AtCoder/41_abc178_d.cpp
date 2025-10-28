#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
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
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
const int LOWER_BOUND = 3, MAX_S = 2e3, M = 1e9 + 7;
LL fac[MAX_S - LOWER_BOUND + 1] = {1};


inline LL my_mod(const LL a)
{
    return (a % M + M) % M;
}


void precalc_fac()
{
    for (LL nr = 1; nr <= MAX_S - LOWER_BOUND; ++nr)
    {
        fac[nr] = my_mod(fac[nr - 1] * nr);
    }
}


LL mod_inverse(LL a, LL m = M - 2)
{
    LL res = 1;
    while (m)
    {
        if (m % 2)
        {
            res = my_mod(res * a);
        }
        a = my_mod(a * a);
        m /= 2;
    }
    return res;
}


inline LL comb(const LL n, const LL k)
{
    return my_mod(fac[n] * my_mod(mod_inverse(fac[k]) * mod_inverse(fac[n - k])));
}


int main()
{
    precalc_fac();
    
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    LL S;
    cin >> S;

    LL res = 0;
    for (LL nr_terms = 1; nr_terms * LOWER_BOUND <= S; ++nr_terms)
    {
        res = my_mod(res + comb(S - LOWER_BOUND * nr_terms + nr_terms - 1, S - LOWER_BOUND * nr_terms));
    }

    cout << res;
}


// Also solvable by coin change DP (see editorial, CF discussion blog) in O(S) (though
// the editorial said a better complexity is possible, just take a look there if you're
// interested sometime).
// Also, even though my solution with combinatorics is O((S / LOWER_BOUND) * log(M)), it can
// be made into O(S / LOWER_BOUND) by precalculating the modular inverses of all the numbers
// from 1 to S, and thereafter the modular inverses of the factorials of all the numbers from
// 1 to S.
