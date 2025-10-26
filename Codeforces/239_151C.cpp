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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    LL q;
    cin >> q;

    LL aux_q = q, prime_fac = 0;
    for (LL fac = 2; fac * fac <= q; ++fac)
    {
        int cur_pow = 0;
        while (q % fac == 0)
        {
            ++cur_pow;
            q /= fac;
        }
        if (cur_pow)
        {
            if (cur_pow > 1 && fac * fac != aux_q)
            {
                cout << "1\n" << fac * fac;
                return 0;
            }
            if (prime_fac && fac * prime_fac != aux_q)
            {
                cout << "1\n" << fac * prime_fac;
                return 0;
            }

            prime_fac = fac;
        }
    }
    if (q > 1 && prime_fac && q * prime_fac != aux_q)
    {
        cout << "1\n" << q * prime_fac;
        return 0;
    }

    if (q == aux_q)
    {
        cout << "1\n0";
    }
    else
    {
        cout << "2";
    }
}
