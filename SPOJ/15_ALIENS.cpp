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
using CD = complex<double>;
using CCD_AMP = const CD&;
const double eps = 1e-6;


inline double length(CCD_AMP a)
{
    return hypot(a.imag(), a.real());
}


inline CD CREATE_VECTOR(CCD_AMP a, CCD_AMP b)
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
    cout.precision(2);
    cout.flags(ios::fixed);

    int c;
    cin >> c;
    while (c--)
    {
        int n;
        cin >> n;
        vector<CD> pnts(n);
        for (auto &pnt : pnts)
        {
            double x, y;
            cin >> x >> y;
            pnt = {x, y};
        }
        static mt19937 rng(chrono::high_resolution_clock::now().time_since_epoch().count());
        shuffle(begin(pnts), end(pnts), rng);
        vector<CD> R;
        Welzl(pnts, R, n);
        cout << radius << "\n" << center.real() << " " << center.imag() << "\n";
    }
}
