#include <iostream>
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

    pll home, uni;
    cin >> home.first >> home.second >> uni.first >> uni.second;
    int n;
    cin >> n;

    int res = 0;
    while (n--)
    {
        static int a, b, c;
        cin >> a >> b >> c;

        static LL &x1 = home.first, &y1 = home.second;
        static LL &x2 = uni.first, &y2 = uni.second;
        LL side1 = a * x1 + b * y1 + c;
        LL side2 = a * x2 + b * y2 + c;
        side1 /= abs(side1), side2 /= abs(side2);

        if (side1 != side2)
        {
            ++res;
        }
    }

    cout << res;
}
