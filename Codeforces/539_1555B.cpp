#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL


int main()
{
    cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cout.precision(6);
    cout.flags(ios::fixed);

    int t;
    cin >> t;
    while (t--)
    {
        int W, H, x1, y1, x2, y2, w, h;
        cin >> W >> H >> x1 >> y1 >> x2 >> y2 >> w >> h;

        if (h > H || w > W)
        {
            cout << "-1\n";
            continue;
        }

        double ans{1e9};
        bool found_sol{false};

        // move left (if needed)
        if (W - (x2 - x1) >= w)
        {
            found_sol = true;
            if (x2 > W - w)
            {
                ans = fmin(ans, fabs(x2 - (W - w)));
            }
            else
            {
                ans = 0;
            }
        }

        // move up (if needed)
        if (y1 + (H - y2) >= h)
        {
            found_sol = true;
            if (y1 < h)
            {
                ans = fmin(ans, fabs(y1 - h));
            }
            else
            {
                ans = 0;
            }
        }

        // move down (if needed)
        if (H - (y2 - y1) >= h)
        {
            found_sol = true;
            if (y2 > H - h)
            {
                ans = fmin(ans, fabs(y2 - (H - h)));
            }
            else
            {
                ans = 0;
            }
        }

        // move right (if needed)
        if (x1 + W - x2 >= w)
        {
            found_sol = true;
            if (x1 < w)
            {
                ans = fmin(ans, fabs(x1 - w));
            }
            else
            {
                ans = 0;
            }
        }

        if (found_sol)
        {
            cout << ans << "\n";
        }
        else
        {
            cout << "-1\n";
        }
    }
}
