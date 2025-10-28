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
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;


inline double sq(const double a)
{
    return a * a;
}


double dist(double x1, double y1, double x2, double y2)
{
    return sqrt(sq(x1 - x2) + sq(y1 - y2));
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.precision(6);
    cout.flags(ios::fixed);

    double a, b, c, d;
    cin >> a >> b >> c >> d;

    const double q = d / b;
    if (q == 1)
    {
        cout << (sq(a) + sq(b) - sq(c) - sq(d)) / (2 * (a - c));
    }
    else
    {
        const double cand1 = (sqrt(sq(q) * (sq(a) - 2 * a * c - sq(b) * sq(q) + sq(b) + sq(c)) + sq(d) * (sq(q) - 1)) + a * sq(q) - c) / (sq(q) - 1);
        const double cand2 = -(sqrt(sq(q) * (sq(a) - 2 * a * c - sq(b) * sq(q) + sq(b) + sq(c)) + sq(d) * (sq(q) - 1)) - a * sq(q) + c) / (sq(q) - 1);

        if (fmin(a, c) < cand1 && cand1 < fmax(a, c))
        {
            cout << cand1;
        }
        else
        {
            cout << cand2;
        }
    }
}


// The easier solution (I did it by finding the equation of the line given by the 2 points (point (G_x, G_y) being
// reflected about the x axis, i.e. becoming (G_x, -G_y)), and then computing the intersection of that line with the
// x axis, *that* intersection being the result):

/*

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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.precision(6);
    cout.flags(ios::fixed);

    double Sx, Sy, Gx, Gy;
    cin >> Sx >> Sy >> Gx >> Gy;

    cout << (Gx * Sy + Sx * Gy) / (Sy + Gy);
}

*/
