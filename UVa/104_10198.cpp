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
using big_nr = int[500];


void Add(big_nr x, big_nr y)
{
    if (x[0] < y[0])
    {
        x[0] = y[0];
    }
    int t = 0;
    for (int i = 1; i <= x[0]; ++i, t /= 10)
    {
        x[i] = (t += x[i] + y[i]) % 10;
    }
    if (t == 1)
    {
        x[++x[0]] = t;
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    while (cin >> n)
    {
        vector<big_nr> dp(n + 1);
        dp[0][0] = dp[0][1] = 1;

        for (int i = 1; i <= n; ++i)
        {
            for (int temp_d = 1; temp_d <= 4; ++temp_d)
            {
                const int d = temp_d == 4 ? 1 : temp_d;
                if (d > i)
                {
                    continue;
                }

                Add(dp[i], dp[i - d]);
            }
        }

        for (int i = dp[n][0]; i >= 1; --i)
        {
            cout << dp[n][i];
        }
        cout << "\n";
    }
}
