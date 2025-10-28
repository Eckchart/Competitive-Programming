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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cout.precision(4);
    cout.flags(ios::fixed);

    int t;
    cin >> t;

    while (t--)
    {
        LD U, V, W, u, v, w;
        cin >> u >> v >> w >> W >> V >> U;

        LD X = (w - U + v) * (U + v + w);
        LD Y = (u - V + w) * (V + w + u);
        LD Z = (v - W + u) * (W + u + v);
        LD x = (U - v + w) * (v - w + U);
        LD y = (V - w + u) * (w - u + V);
        LD z = (W - u + v) * (u - v + W);
        LD a = sqrt(x * Y * Z), b = sqrt(y * Z * X), c = sqrt(z * X * Y), d = sqrt(x * y * z);

        cout << sqrt((-a + b + c + d) * (a - b + c + d) * (a + b - c + d) * (a + b + c - d)) / (192 * u * v * w) << "\n";
    }
}
