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


static inline int get_idx(const char chr)
{
    static const array<char, 4> hash{'A', 'C', 'G', 'T'};
    return find(begin(hash), end(hash), chr) - begin(hash);
}


inline ll my_mod(const ll a)
{
    return a % M;
}


inline int fast_exp(ll a, int b)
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

    ll n;
    string s;
    cin >> n >> s;
    
    int occ[4]{};
    for (const char chr : s)
    {
        ++occ[get_idx(chr)];
    }

    sort(begin(occ), end(occ), greater<int>());
    int cnt_max_occ;
    for (cnt_max_occ = 1; cnt_max_occ < 4 && occ[cnt_max_occ] == occ[cnt_max_occ - 1]; ++cnt_max_occ)
        ;
    
    cout << fast_exp(cnt_max_occ, n);
}
