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
const int M = 1e9 + 7;


inline ll my_mod(const ll a)
{
    return (a % M + M) % M;
}


ll get_fac(const ll n, const int down_to = 0)
{
    ll res = 1;
    for (ll cur_nr = n; cur_nr > down_to; --cur_nr)
    {
        res = my_mod(res * cur_nr);
    }
    return res;
}


ll fast_exp(ll a, int b = M - 2)
{
    ll res = 1;
    while (b)
    {
        if (b % 2)
        {
            res = my_mod(res * a);
        }
        a = my_mod(a * a);
        b /= 2;
    }
    return res;
}


ll comb(const ll n, const ll k)
{
    return my_mod(get_fac(n, n - k) * fast_exp(get_fac(k)));
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, a, b;
    cin >> n >> a >> b;

    cout << my_mod(fast_exp(2, n) - 1 - comb(n, a) - comb(n, b));
}
