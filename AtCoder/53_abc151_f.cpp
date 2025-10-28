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
const double eps = 1e-6;


inline double length(CCD_AMP a)
{
    return hypot(a.imag(), a.real());
}


CD CREATE_VECTOR(CCD_AMP a, CCD_AMP b)
{
    return b - a;
}


inline double CROSS_PRODUCT(CCD_AMP a, CCD_AMP b)
{
    return (conj(a) * b).imag();
}


bool set_segs_intersect(CCD_AMP a, CCD_AMP b, CCD_AMP c, CCD_AMP d, CD &intersect)
{
    double d1 = CROSS_PRODUCT(CREATE_VECTOR(b, a), CREATE_VECTOR(c, d)), d2 = CROSS_PRODUCT(CREATE_VECTOR(c, a), CREATE_VECTOR(c, d));
    double d3 = CROSS_PRODUCT(CREATE_VECTOR(b, a), CREATE_VECTOR(c, a));

    if (fabs(d1) < eps)
    {
        return false;
    }

    double t1 = d2 / d1, t2 = d3 / d1;
    intersect = a + (b - a) * t1;

    if (t1 < -eps || t2 < -eps || t2 > 1 + eps)
    {
        return false;
    }
    return true;
}


pair<double, CD> find_circle(CCD_AMP a, CCD_AMP b, CCD_AMP c)
{
    CD median1 = (a + b) / 2.0, vec1 = CREATE_VECTOR(a, b), perp_vec1(vec1.imag(), -vec1.real());
    CD median2 = (b + c) / 2.0, vec2 = CREATE_VECTOR(c, b), perp_vec2(vec2.imag(), -vec2.real());
    CD end1 = median1 + perp_vec1, end2 = median2 + perp_vec2, center;
    set_segs_intersect(median1, end1, median2, end2, center);

    return {length(a - center), center};
}


CD center;
double radius;
void Welzl(vector<CD> &points, vector<CD> &R, int &n)
{
    if (n == 0 && R.size() == 2)
    {
        center = (R[0] + R[1]) / 2.0;
        radius = length(R[0] - center);
    }
    else if (R.size() == 3)
    {
        tie(radius, center) = find_circle(R[0], R[1], R[2]);
    }
    else if (n == 0)
    {
        center = radius = 0;
        if (!R.empty())
        {
            center = R[0];
        }
    }
    else
    {
        --n;
        Welzl(points, R, n);
        if (length(points[n] - center) > radius)
        {
            R.emplace_back(points[n]);
            Welzl(points, R, n);
            R.pop_back();
        }
        ++n;
    }
};


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.precision(6);
    cout.flags(ios::fixed);

    int N;
    cin >> N;

    vector<CD> points;
    for (int i = 0; i < N; ++i)
    {
        double x, y;
        cin >> x >> y;

        points.emplace_back(CD{x, y});
    }
    shuffle(begin(points), end(points), default_random_engine());

    vector<CD> R;
    Welzl(points, R, N);

    cout << radius;
}
