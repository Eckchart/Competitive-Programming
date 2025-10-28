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
using CD = complex<double>;
using CCD_AMP = const CD&;
const double pi = acos(-1), EPSILON = 1e-9;


inline CD CREATE_VECTOR(CCD_AMP a, CCD_AMP b)
{
    return b - a;
}


inline double CROSS_PRODUCT(CCD_AMP a, CCD_AMP b)
{
    return (conj(a) * b).imag();
}


inline double length(CCD_AMP a)
{
    return hypot(a.imag(), a.real());
}


bool set_segs_intersect(CCD_AMP a, CCD_AMP b, CCD_AMP c, CCD_AMP d, CD &intersect)
{
    double d1 = CROSS_PRODUCT(CREATE_VECTOR(b, a), CREATE_VECTOR(c, d)), d2 = CROSS_PRODUCT(CREATE_VECTOR(c, a), CREATE_VECTOR(c, d));
    double d3 = CROSS_PRODUCT(CREATE_VECTOR(b, a), CREATE_VECTOR(c, a));

    if (fabs(d1) < EPSILON)
    {
        return false;
    }

    double t1 = d2 / d1, t2 = d3 / d1;
    intersect = a + (b - a) * t1;

    if (t1 < -EPSILON || t2 < -EPSILON || t2 > 1 + EPSILON)
    {
        return false;
    }
    return true;
}


double find_radius(CCD_AMP a, CCD_AMP b, CCD_AMP c)
{
    CD median1 = (a + b) / 2.0, vec1 = CREATE_VECTOR(a, b), perp_vec1(vec1.imag(), -vec1.real());
    CD median2 = (b + c) / 2.0, vec2 = CREATE_VECTOR(c, b), perp_vec2(vec2.imag(), -vec2.real());
    CD end1 = median1 + perp_vec1, end2 = median2 + perp_vec2, center;
    set_segs_intersect(median1, end1, median2, end2, center);

    return length(a - center);
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cout.precision(2);
    cout.flags(ios::fixed);

    double x1, y1, x2, y2, x3, y3;
    while (cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3)
    {
        CD a = CD(x1, y1), b = CD(x2, y2), c = CD(x3, y3);
        
        cout << 2 * find_radius(a, b, c) * pi << "\n";
    }
}
