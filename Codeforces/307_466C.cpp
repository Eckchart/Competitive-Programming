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


inline ll suf(const int pos, const ll tot_sum, const vector<ll> &pref)
{
    return tot_sum - pref[pos - 1];
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    vector<ll> nrs(n);
    for (ll &nr : nrs)
    {
        cin >> nr;
    }
    vector<ll> pref(n);
    partial_sum(begin(nrs), end(nrs), begin(pref));

    const ll tot_sum = pref[n - 1];
    ll res = 0, cnt_i = 0;
    for (int pos = 1; pos < n - 1; ++pos)
    {
        if (3 * pref[pos - 1] == tot_sum)  // found i
        {
            ++cnt_i;
        }
        // Could also just check if pref[pos] == total_sum / 3 + total_sum / 3 == 2 * total_sum / 3 =>
        // => 3 * pref[pos] == 2 * total_sum, if you don't want to use the suffix (sum) idea/concept
        // at all.
        if (3 * suf(pos + 1, tot_sum, pref) == tot_sum)  // found j
        {
            res += cnt_i;
        }
    }

    cout << res;
}
