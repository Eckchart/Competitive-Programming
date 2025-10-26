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
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
const int M = 1e9 + 7;


inline LL my_mod(const LL a)
{
    return a % M;
}


LL mod_fac(const int a)
{
    LL res = 1;
    for (LL i = 2; i <= a; ++i)
    {
        res = my_mod(res * i);
    }
    return res;
}


LL solve(const int n, const int x, const int pos)
{
    LL left = 0, right = n, mid, nr_taken1 = 0, nr_taken2 = 0, res = 1;
    while (left < right)
    {
        mid = (left + right) / 2;

        if (pos < mid)
        {
            if (nr_taken2 == n - x)
            {
                return 0;
            }
            res = my_mod(res * (n - x - nr_taken2++));
            right = mid;  // [x + 1, n]
        }
        else if (pos > mid)
        {
            if (nr_taken1 == x - 1)
            {
                return 0;
            }
            res = my_mod(res * (x - 1 - nr_taken1++));
            left = mid + 1;  // [1, x - 1]
        }
        else
        {
            left = mid + 1;
        }
    }

    return my_mod(res * mod_fac(n - (nr_taken1 + nr_taken2 + 1)));
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, x, pos;
    cin >> n >> x >> pos;
    
    cout << solve(n, x, pos);
}
