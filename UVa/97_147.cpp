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
const double eps = 1e-7;
const int money[] = {1, 2, 4, 10, 20, 40, 100, 200, 400, 1000, 2000}, MAX_VAL = 6e3;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.precision(2);
    cout.flags(ios::fixed);

    double n;
    while (cin >> n, n != 0.00)
    {
        // It seems that you can also multiply 'n' by 20 (and have 'val' (the result) always be an integer).
        const int val = n * 20 + eps;

        // dp[q] - number of ways we can write 'q' as a linear combination of the numbers in 'money[]',
        // where 'q' is the (remaining) amount of money we have (left).
        // Also, dp[0] = 1, because of the empty sum..., and stuff ;d
        ll dp[MAX_VAL + 1]{1};
        for (const int bill : money)
        {
            for (int cur_cost = bill; cur_cost <= MAX_VAL; ++cur_cost)
            {
                dp[cur_cost] += dp[cur_cost - bill];
            }
        }

        cout << setw(6) << n << setw(17) << dp[val] << "\n";
    }
}
