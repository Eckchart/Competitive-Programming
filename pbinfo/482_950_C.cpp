#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ifstream cin("cerc3.in");
    ofstream cout("cerc3.out");

    int n;
    cin >> n;

    vector<pi> intervals(n);
    for (auto &interval : intervals)
    {
        int x, r;
        cin >> x >> r;

        interval.first = x - r;
        interval.second = x + r;
    }
    sort(begin(intervals), end(intervals), [](const pi &interval1, const pi &interval2) -> bool
    {
        return interval1.second < interval2.second;
    });

    int res{1}, cur_right_bound = intervals.front().second;
    for (int i = 1; i < n; ++i)
    {
        if (intervals[i].first > cur_right_bound)
        {
            ++res;
            cur_right_bound = intervals[i].second;
        }
    }

    cout << res;
}


// ACTIVITY SELECTION PROBLEM.
// I reckon it's quite different if the y-coordinate isn't necessarily 0 (it'd kinda be like 2d 'activity selection problem', i.e.
// the 2d version of this code (which, this code is 1d))...
