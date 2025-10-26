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
const int M = 1e9 + 9;


inline ll my_mod(const ll a)
{
    return a % M;
}


ll fast_exp(ll a, int b)
{
    ll res = 1;
    while (b)
    {
        if (b & 1)
        {
            res = my_mod(res * a);
        }
        a = my_mod(a * a);
        b >>= 1;
    }
    return res;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    ll n, m, k;
    cin >> n >> m >> k;

    const ll nr_hits_counter = max(0ll, n / k - n + m);
    cout << my_mod(my_mod(2 * k * (fast_exp(2, nr_hits_counter) - 1)) + m - nr_hits_counter * k);
}
