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
    ifstream cin("dreptunghi2.in");
    ofstream cout("dreptunghi2.out");
    cout.precision(3);
    cout.flags(ios::fixed);

    int T;
    cin >> T;

    while (T--)
    {
        int N;
        cin >> N;

        vector<pi> pnts;
        pi top_left{1, 1e9}, top_right{-1, -1e9}, bot_right{1, -1e9}, bot_left{-1, 1e9};
        for (int i = 0; i < N; ++i)
        {
            int x, y;
            cin >> x >> y;

            pnts.emplace_back(x, y);
            top_left.second = min(top_left.second, x - y);
            top_right.second = max(top_right.second, x + y);
            bot_right.second = max(bot_right.second, x - y);
            bot_left.second = min(bot_left.second, x + y);
        }

        if (N == 1)
        {
            cout << 0. << "\n";
            continue;
        }

        vector<pi> slopes;
        for (int i = 0; i + 1 < N; ++i)
        {
            slopes.emplace_back(pnts[i].second - pnts[i + 1].second, pnts[i].first - pnts[i + 1].first);
        }
        sort(begin(slopes), end(slopes), [](const pi &slope1, const pi &slope2)
        {
            return slope1.first * slope2.second < slope1.second * slope2.first;
        });

        auto are_eq = [](const pi &frac1, const pi &frac2) -> bool
        {
            return frac1.first * frac2.second == frac1.second * frac2.first;
        };

        int i;
        for (i = 0; i + 1 < N - 1 && are_eq(slopes[i], slopes[i + 1]); ++i)
            ;
        if (i + 1 == N - 1)
        {
            cout << 0. << "\n";
            continue;
        }

        auto get_pnt = [&](const int m1, const int b1, const int m2, const int b2) -> pd
        {
            const double res_x = (double)(b1 - b2) / (m2 - m1);
            return {res_x, m1 * res_x + b1};
        };

        top_left.second *= -1;
        bot_right.second *= -1;
        const auto p1 = get_pnt(bot_right.first, bot_right.second, bot_left.first, bot_left.second);
        const auto p2 = get_pnt(bot_left.first, bot_left.second, top_left.first, top_left.second);
        const auto p3 = get_pnt(top_left.first, top_left.second, top_right.first, top_right.second);

        auto dist = [](const double x1, const double y1, const double x2, const double y2) -> double
        {
            return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
        };

        cout << dist(p1.first, p1.second, p2.first, p2.second) * dist(p2.first, p2.second, p3.first, p3.second) << "\n";
    }
}
