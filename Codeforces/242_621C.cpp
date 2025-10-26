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
    cout.precision(6);
    cout.flags(ios::fixed);

    int n, p;
    cin >> n >> p;

    vector<pll> ranges(n);
    for (pll &range : ranges)
    {
        cin >> range.first >> range.second;
    }

    double res = 0;
    for (int i = 0; i < n - 1; ++i)
    {
        const LL l1 = ranges[i].first, r1 = ranges[i].second, l2 = ranges[i + 1].first, r2 = ranges[i + 1].second;
        const LL len1 = r1 - l1 + 1, len2 = r2 - l2 + 1, nr_mult_p1 = r1 / p - (l1 - 1) / p, nr_mult_p2 = r2 / p - (l2 - 1) / p;

        res += 2000.0 * (((double)nr_mult_p1 * len2 + nr_mult_p2 * len1 - nr_mult_p1 * nr_mult_p2) / (len1 * len2));
    }
    const LL l1 = ranges.front().first, r1 = ranges.front().second, l2 = ranges.back().first, r2 = ranges.back().second;
    const LL len1 = r1 - l1 + 1, len2 = r2 - l2 + 1, nr_mult_p1 = r1 / p - (l1 - 1) / p, nr_mult_p2 = r2 / p - (l2 - 1) / p;
    res += 2000.0 * (((double)nr_mult_p1 * len2 + nr_mult_p2 * len1 - nr_mult_p1 * nr_mult_p2) / (len1 * len2));

    cout << res;
}
