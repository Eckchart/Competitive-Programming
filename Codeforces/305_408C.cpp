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


int gcd(int a, int b)
{
    while (b)
    {
        const int aux = b;
        b = a % b;
        a = aux;
    }
    return a;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int a, b;
    cin >> a >> b;
    if (gcd(a, b) == 1)  // Just a necessary but not sufficient condition :)
    {
        cout << "NO";
        return 0;
    }

    int x, y;
    for (int temp_x = 1; temp_x < a; ++temp_x)
    {
        if (sqrt(a * a - temp_x * temp_x) == floor(sqrt(a * a - temp_x * temp_x)))
        {
            // One vector (side) found: vector AB (A(0, 0), B(x, y)) of length 'a'.
            // We also found a vector AC, perpendicular (orthogonal) to AB (of coords. (y, -x)
            // or (-y, x), in this case we use the former coordinates), but we need to see if we
            // can extend/reduce its length so that its length will be equal to 'b'.
            x = temp_x, y = sqrt(a * a - temp_x * temp_x);

            const int _gcd = gcd(x, y);
            const int gcd_nx = y / _gcd, gcd_ny = -x / _gcd, gcd_len = sqrt(gcd_nx * gcd_nx + gcd_ny * gcd_ny);
            // See if it's possible to extend length of AC so that its length will be equal to 'b'.
            // 'b % gcd_len' may be false, even if gcd(a, b) > 1. In fact, if gcd(a, b) > 1, that just
            // guarantees that b % gcd_Len = 0 at least once, *if* we even get here (i.e. if 'a' can even
            // be part of a Pythagorean triple).
            if (b % gcd_len)
            {
                continue;
            }
            const int k = b / gcd_len;
            // See if the resulting AC vector will be parallel to the y-axis (due to how we construct the AC
            // vector, it can't ever be parallel to the x-axis, which is very easy to see if you draw the
            // construction of the vectors).
            if (k * gcd_nx == x)
            {
                continue;
            }

            cout << "YES\n0 0\n" << x << " " << y << "\n" << gcd_nx * k << " " << gcd_ny * k;
            return 0;
        }
    }

    cout << "NO";
}
