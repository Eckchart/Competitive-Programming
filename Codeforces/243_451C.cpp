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
LL n, k, d1, d2;


bool get_res(const LL d1, const LL d2)
{
    if (n % 3)
    {
        return false;
    }

    if ((k + d2 - d1) % 3 || k + d2 - d1 < 0)
    {
        return false;
    }
    const LL x2 = (k + d2 - d1) / 3;
    const LL x1 = d1 + x2, x3 = k - x1 - x2;
    if (x1 < 0 || x3 < 0 || x1 > n / 3 || x2 > n / 3 || x3 > n / 3)
    {
        return false;
    }

    return true;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        cin >> n >> k >> d1 >> d2;

        bool nnyyees = false;
        for (const int sign1 : {-1, 1})
        {
            for (const int sign2 : {-1, 1})
            {
                nnyyees |= get_res(d1 * sign1, d2 * sign2);
            }
        }

        cout << (nnyyees ? "yes\n" : "no\n");
    }
}