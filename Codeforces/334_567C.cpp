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
const int MAX_ABS_NR = 1e9;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    ll k;
    cin >> n >> k;

    unordered_map<int, ll> cur_pref_occ, to_del;
    for (auto &um : vector<unordered_map<int, ll>>{cur_pref_occ, to_del})
    {
        um.reserve(12 * n);
        um.max_load_factor(0.25);
    }
    ll res = 0;
    while (n--)
    {
        int nr;
        cin >> nr;

        if (abs(nr) <= MAX_ABS_NR / (k * k))
        {
            to_del[nr * k * k] += cur_pref_occ[nr * k];
        }
        if (nr % (k * k) == 0)
        {
            res += cur_pref_occ[nr / k] * cur_pref_occ[nr / (k * k)] - to_del[nr];
        }
        ++cur_pref_occ[nr];
    }

    cout << res;
}
