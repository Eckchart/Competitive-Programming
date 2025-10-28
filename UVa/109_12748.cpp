#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


inline int sq(const int a)
{
    return a * a;
}


inline bool is_inside_circle(const pi &pnt, const pi &circle, const int rad)
{
    return sq(pnt.first - circle.first) + sq(pnt.second - circle.second) <= sq(rad);
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int T;
    cin >> T;

    for (int CASE_NR = 1; CASE_NR <= T; ++CASE_NR)
    {
        int n, y;
        cin >> n >> y;

        // (router[0], router[1]) -> (x, y) coords. of the router;
        // router[2] -> radius.
        vector<array<int, 3>> routers(n);
        for (auto &router : routers)
        {
            cin >> router[0] >> router[1] >> router[2];
        }

        cout << "Case " << CASE_NR << ":\n";
        while (y--)
        {
            int my_pos_x, my_pos_y;
            cin >> my_pos_x >> my_pos_y;

            bool am_within_some_router{false};
            for (const auto &router : routers)
            {
                if (is_inside_circle({my_pos_x, my_pos_y}, {router[0], router[1]}, router[2]))
                {
                    am_within_some_router = true;
                    break;
                }
            }

            cout << (am_within_some_router ? "Yes\n" : "No\n");
        }
    }
}
