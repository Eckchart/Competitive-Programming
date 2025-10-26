#include <fstream>
#include <iostream>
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
#include <tuple>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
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
const LL M = 1e6 + 3;
const int MAX_VAL = 1e5;
LL fac[MAX_VAL + 1] = {1};


inline LL my_mod(const LL a, const LL m = M)
{
    return (a % m + m) % m;
}


void precalc_fac()
{
    for (LL val = 1; val <= MAX_VAL; ++val)
    {
        fac[val] = my_mod(fac[val - 1] * val);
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


int main()
{
    precalc_fac();
    
    ifstream cin("probleme.in");
    ofstream cout("probleme.out");

    LL n, m, k, s;
    cin >> n >> m >> k >> s;
    if (k < s)
    {
        cout << "0";
        return 0;
    }

    LL res = 0;
    for (LL i = s; i <= m && n - i - k + s >= 0; ++i)
    {
        LL frac1 = my_mod(fac[i - 1] * my_mod(mod_inverse(fac[s - 1]) * mod_inverse(fac[i - s])));
        LL frac2 = my_mod(fac[n - i] * my_mod(mod_inverse(fac[k - s]) * mod_inverse(fac[n - i - k + s])));

        res = my_mod(res + my_mod(frac1 * frac2));
    }

    cout << res;
}
