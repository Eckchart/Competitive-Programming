#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const double eps = 1e-6;


inline bool is_eq(const double a, const double b)
{
    return fabs(a - b) <= eps;
}


inline int sq(const int a)
{
    return a * a;
}


inline double dist(const pi &pnt1, const pi &pnt2)
{
    return sqrt(sq(pnt1.first - pnt2.first) + sq(pnt1.second - pnt2.second));
}


inline double Heron(const double a, const double b, const double c)
{
    const double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}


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

        vector<int> pnts(n);
        for (int &pnt : pnts)
        {
            cin >> pnt;
        }

        vector<double> all_areas;
        for (int i = 0; i < n - 1; ++i)
        {
            for (int j = i + 1; j < n; ++j)
            {
                const double side1 = dist({pnts[i], 0}, {0, 1}), side2 = dist({pnts[j], 0}, {0, 1}), side3 = dist({pnts[i], 0}, {pnts[j], 0});

                all_areas.emplace_back(Heron(side1, side2, side3));
            }
        }
        sort(begin(all_areas), end(all_areas));

        int res{};
        for (int i = 0, new_size{(n * (n - 1)) / 2}; i < new_size; ++i)
        {
            for (; i < new_size - 1 && is_eq(all_areas[i], all_areas[i + 1]); ++i)
                ;
            ++res;
        }

        cout << res << "\n";
    }
}
