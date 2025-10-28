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
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
using CD = complex<double>;
using CCD_AMP = const CD&;
const double eps = 1e-4;


int real_compare(double a, double b)
{
    if (fabs(a - b) <= eps)
    {
        return 0;
    }
    return a < b ? -1 : 1;
}


inline double sq(const double a)
{
    return a * a;
}


inline double theta(CCD_AMP a)
{
    return atan2(a.imag(), a.real());
}


inline double length(CCD_AMP a)
{
    return hypot(a.imag(), a.real());
}


inline double DOT_PRODUCT(CCD_AMP a, CCD_AMP b)
{
    return (conj(a) * b).real();
}


inline bool are_equal(CCD_AMP a, CCD_AMP b)
{
    return DOT_PRODUCT(b - a, b - a) < eps;
}


vector<CD> circle_circle_intersect(CCD_AMP center1, const double radius1, CCD_AMP center2, const double radius2)
{
    auto make_safe_acos = [](const double t) -> double
    {
        if (t > 1)
        {
            return 1;
        }
        if (t < -1)
        {
            return -1;
        }
        return t;
    };
    auto get_angle = [&](const double a, const double b, const double c) -> double
    {
        double t = b * b + c * c - a * a;
        t /= 2 * b * c;
        return acos(make_safe_acos(t));
    };


    if (are_equal(center1, center2) && real_compare(radius1, radius2) == 0 && real_compare(radius1, 0) > 0)
    {
        return vector<CD>(3, center1);
    }

    double ang1 = theta(center2 - center1), ang2 = get_angle(radius2, length(center2 - center1), radius1);
    if (isnan(ang2))
    {
        ang2 = 0;
    }

    vector<CD> res{polar(radius1, ang1 + ang2) + center1};
    if (real_compare(DOT_PRODUCT(res[0] - center1, res[0] - center1), radius1 * radius1) != 0
        || real_compare(DOT_PRODUCT(res[0] - center2, res[0] - center2), radius2 * radius2) != 0)
    {
        return vector<CD>();
    }

    res.emplace_back(polar(radius1, ang1 - ang2) + center1);
    if (are_equal(res[0], res[1]))
    {
        res.pop_back();
    }

    return res;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cout.precision(3);
    cout.flags(ios::fixed);
    
    pld coords_c1, coords_c2;
    double r1, r2;
    while (cin >> coords_c1.first >> coords_c1.second >> r1 >> coords_c2.first >> coords_c2.second >> r2)
    {
        const CD c1(coords_c1.first, coords_c1.second), c2(coords_c2.first, coords_c2.second);

        vector<CD> intersections(circle_circle_intersect(c1, r1, c2, r2));
        if (intersections.size() == 3)
        {
            cout << "THE CIRCLES ARE THE SAME\n";
        }
        else if (intersections.empty())
        {
            cout << "NO INTERSECTION\n";
        }
        else
        {
            sort(begin(intersections), end(intersections), [](CCD_AMP inter1, CCD_AMP inter2)
            {
                if (inter1.real() == inter2.real())
                {
                    return inter1.imag() < inter2.imag();
                }
                return inter1.real() < inter2.real();
            });
            for (const CD &intersection : intersections)
            {
                cout << "(" << intersection.real() + eps << "," << intersection.imag() + eps << ")";
            }
            cout << "\n";
        }
    }
}
