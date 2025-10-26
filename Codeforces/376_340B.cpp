#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


inline pi operator-(const pi &p1, const pi &p2)
{
    return {p1.first - p2.first, p1.second - p2.second};
}


inline int CROSS_PRODUCT(const pi &a, const pi &b)
{
    return a.first * b.second - a.second * b.first;
}


inline pi CREATE_VECTOR(const pi &a, const pi &b)
{
    return b - a;
}


inline int sq(const int a)
{
    return a * a;
}


int CCW(const pi &p0, const pi &p1, const pi &p2)
{
    pi v1(CREATE_VECTOR(p0, p1)), v2(CREATE_VECTOR(p0, p2));
    if (CROSS_PRODUCT(v1, v2) > 0)
    {
        return +1;
    }
    if (CROSS_PRODUCT(v1, v2) < 0)
    {
        return -1;
    }
    if (v1.first * v2.first < 0 || v1.second * v2.second < 0)
    {
        return -1;
    }
    if (sq(v1.first) + sq(v1.second) < sq(v2.first) + sq(v2.second))
    {
        return +1;
    }

    return 0;
}


// *Det*erminant formula for the *area* of triangle, given its
// 3 corners as coordinate points in the Euclidean plane.
inline double det_area(const pi &A, const pi &B, const pi &C)
{
    return abs((A.first * (B.second - C.second) + B.first * (C.second - A.second) + C.first * (A.second - B.second))) / 2.0;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.precision(9);
    cout.flags(ios::fixed);

    int n;
    cin >> n;

    vector<pi> coords(n);
    for (pi &coord : coords)
    {
        cin >> coord.first >> coord.second;
    }

    double res{};
    for (int i = 0; i < n - 1; ++i)
    {
        for (int j = i + 1; j < n; ++j)
        {
            double max_area_neg{}, max_area_pos{};
            for (int k = 0; k < n; ++k)
            {
                if (k == i || k == j)
                {
                    continue;
                }

                if (CCW(coords[i], coords[j], coords[k]) < 0)
                {
                    max_area_neg = max(max_area_neg, det_area(coords[i], coords[j], coords[k]));
                }
                else
                {
                    max_area_pos = max(max_area_pos, det_area(coords[i], coords[j], coords[k]));
                }
            }

            if (max_area_neg && max_area_pos)
            {
                res = max(res, max_area_neg + max_area_pos);
            }
        }
    }

    cout << res;
}
