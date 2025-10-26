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


inline bool is_in_bounds(const int nr, const int n)
{
    return 1 <= nr && nr <= n;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n, a, b, c, d;
    cin >> n >> a >> b >> c >> d;

    LL res = 0;
    for (int x1 = 1; x1 <= n; ++x1)
    {
        if (!is_in_bounds(b - c + x1, n) || !is_in_bounds(a - d + x1, n) || !is_in_bounds(a + b - c - d + x1, n))
        {
            continue;
        }

        res += n;
    }

    cout << res;
}
