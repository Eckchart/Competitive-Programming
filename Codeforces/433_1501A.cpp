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
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<pi> schedules(n);
        for (auto &schedule : schedules)
        {
            cin >> schedule.first >> schedule.second;
        }
        vector<int> tm(n);
        for (auto &delay : tm)
        {
            cin >> delay;
        }

        ll cur_arrival_time{schedules[0].first + tm[0]};
        for (int i = 1; i < n; ++i)
        {
            const ll departure_time = max(cur_arrival_time + (schedules[i - 1].second - schedules[i - 1].first + 1) / 2, (ll)schedules[i - 1].second);
            cur_arrival_time = departure_time + schedules[i].first - schedules[i - 1].second + tm[i];
        }

        cout << cur_arrival_time << "\n";
    }
}
