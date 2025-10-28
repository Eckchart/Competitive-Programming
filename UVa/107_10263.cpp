#include <bits/stdc++.h>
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
const double eps = 1e-4;
CD M;


int real_compare(double a, double b)
{
    if (fabs(a - b) <= eps)
    {
        return 0;
    }
    return a < b ? -1 : 1;
}


inline CD CREATE_VECTOR(CCD_AMP a, CCD_AMP b)
{
    return b - a;
}


inline double length(CCD_AMP a)
{
    return hypot(a.imag(), a.real());
}


inline CD normalise(CCD_AMP a)
{
    return a / length(a);
}


inline double DOT_PRODUCT(CCD_AMP a, CCD_AMP b)
{
    return (conj(a) * b).real();
}


inline bool is_on_segment(CCD_AMP A, CCD_AMP B, CCD_AMP C)
{
    double len_AB = length(CREATE_VECTOR(A, B)), len_AC = length(CREATE_VECTOR(A, C)),
           len_CB = length(CREATE_VECTOR(C, B));
    
    return real_compare(len_AB - (len_AC + len_CB), 0) == 0;
}


// Calculate projection (its coordinates) of vector (endpoint1 -> M) onto vector (endpoint1 -> endpoint2),
// and update the result, if this current projection is better (distance from it to M is smaller) than
// what we had before.
void update_cur_proj(CCD_AMP endpoint1, CCD_AMP endpoint2, pair<CD, double> &best_proj)
{
    const CD a = CREATE_VECTOR(endpoint1, M), b = CREATE_VECTOR(endpoint1, endpoint2);
    const CD scalar_proj = DOT_PRODUCT(a, normalise(b)), origin_vec_proj = scalar_proj * normalise(b);
    const CD seg_proj = origin_vec_proj + endpoint1;

    // If the projection is *not* on the segment (i.e. the angle between the vectors 'endpoint1 -> M',
    // 'endpoint1 -> endpoint2' is in the interval (90, 270) (OR the angle between the vectors
    // 'endpoint2 -> endpoint1' and 'endpoint2 -> M' is in the interval (90, 270)) (I think that's when
    // it happens)(...,,)), the answer is the endpoint (of the current segment) with the minimum distance
    // between it and 'M'.
    if (!is_on_segment(endpoint1, endpoint2, seg_proj))
    {
        const double dist1 = length(CREATE_VECTOR(M, endpoint1)), dist2 = length(CREATE_VECTOR(M, endpoint2));
        if (real_compare(dist1, dist2) == -1 && real_compare(dist1, best_proj.second) == -1)
        {
            best_proj = {endpoint1, dist1};
        }
        else if (real_compare(dist2, best_proj.second) == -1)
        {
            best_proj = {endpoint2, dist2};
        }
    }
    else
    {
        const double cur_dist = length(CREATE_VECTOR(M, seg_proj));
        if (real_compare(cur_dist, best_proj.second) == -1)
        {
            best_proj = {seg_proj, cur_dist};
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.precision(4);
    cout.flags(ios::fixed);

    double xm, ym;  // 'M' may not always have integer coordinates.
    while (cin >> xm >> ym)
    {
        int N;
        cin >> N;

        M = {xm, ym};
        vector<CD> pnts(N + 1);
        for (CD &pnt : pnts)
        {
            double x, y;  // The segments' endpoints may not always have integer coordinates.
            cin >> x >> y;
            pnt = {x, y};
        }

        // Fun edge case (you do get AC without it, though) :)
        if (N == 0)
        {
            cout << pnts.front().real() << "\n" << pnts.front().imag() << "\n";
            continue;
        }

        // .first = coordinates of projection;
        // .second = distance from projection to 'M'.
        pair<CD, double> best_proj;
        best_proj.second = 1e18;
        for (int i = 0; i < N; ++i)
        {
            const CD endpoint1 = pnts[i], endpoint2 = pnts[i + 1];

            update_cur_proj(endpoint1, endpoint2, best_proj);
        }

        cout << best_proj.first.real() << "\n" << best_proj.first.imag() << "\n";
    }
}


// Also probably a simpler solution (with the main function calculating the distance from point 'M'
// to segment 'A-C'):
/*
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
using CD = complex<double>;
using CCD_AMP = const CD&;
// #define LOCAL
const double eps = 1e-4;


inline int real_compare(const double a, const double b)
{
    if (fabs(a - b) <= eps)
    {
        return 0;
    }
    return a < b ? -1 : 1;
}


inline CD CREATE_VECTOR(CCD_AMP a, CCD_AMP b)
{
    return b - a;
}


inline double DOT_PRODUCT(CCD_AMP a, CCD_AMP b)
{
    return (conj(a) * b).real();
}


inline double length(CCD_AMP a)
{
    return hypot(a.imag(), a.real());
}


// Distance from point 'C' to segment 'A-B'.
inline void update_dist_to_segment(CCD_AMP A, CCD_AMP B, CCD_AMP C, pair<double, CD> &best_pnt)
{
    CCD_AMP AB = CREATE_VECTOR(A, B), AC = CREATE_VECTOR(A, C),
            BC = CREATE_VECTOR(B, C);
    double d1 = DOT_PRODUCT(AB, AC), d2 = DOT_PRODUCT(AB, AB);

    if (d1 <= 0)
    {
        const CD point = A;
        const double cur_dist{length(AC)};
        if (real_compare(cur_dist, best_pnt.first) == -1)
        {
            best_pnt = {cur_dist, point};
        }
    }
    else if (d2 <= d1)
    {
        const CD point = B;
        const double cur_dist{length(BC)};
        if (real_compare(cur_dist, best_pnt.first) == -1)
        {
            best_pnt = {cur_dist, point};
        }
    }
    else
    {
        double t = d1 / d2;
        const CD point = A + t * AB;
        const double cur_dist{length(C - (A + AB * t))};
        if (real_compare(cur_dist, best_pnt.first) == -1)
        {
            best_pnt = {cur_dist, point};
        }
    }
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif

    cout.precision(4);
    cout.flags(ios::fixed);
    double xm, ym;
    while (cin >> xm >> ym)
    {
        int N;
        cin >> N;

        const CD M = {xm, ym};
        vector<CD> pnts(N + 1);
        for (auto &pnt : pnts)
        {
            double x, y;
            cin >> x >> y;
            pnt = {x, y}; 
        }
        if (N == 0)
        {
            cout << pnts.front().real() << "\n" << pnts.front().imag() << "\n";
            continue;
        }
        
        pair<double, CD> best_pnt;
        best_pnt.first = 9e18;
        for (int i = 0; i + 1 < N + 1; ++i)
        {
            const CD endpoint1 = pnts[i], endpoint2 = pnts[i + 1];
            update_dist_to_segment(endpoint1, endpoint2, M, best_pnt);
        }
        cout << best_pnt.second.real() << "\n" << best_pnt.second.imag() << "\n";
    }
}
*/
