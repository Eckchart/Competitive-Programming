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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, k;
    cin >> n >> k;

    vector<ll> nrs(n);
    for (ll &nr : nrs)
    {
        cin >> nr;
    }
    sort(begin(nrs), end(nrs), greater<ll>());

    vector<ll> pref(n);
    partial_sum(begin(nrs), end(nrs), begin(pref));

    pii res;
    for (int i = 0; i < n; ++i)
    {
        int left = 1, right = n - i, cnt;
        while (left <= right)
        {
            cnt = (left + right) / 2;

            if (nrs[i] * cnt - (pref[i + cnt - 1] - (i > 0 ? pref[i - 1] : 0)) > k)
            {
                right = cnt - 1;
            }
            else
            {
                left = cnt + 1;
            }
        }

        if (right >= res.first)
        {
                /* assert(res.second == 0 || nrs[i] <= res.second); */
            res = {right, nrs[i]};
        }
    }

    cout << res.first << " " << res.second;
}
