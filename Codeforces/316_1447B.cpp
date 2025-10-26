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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;
    
    while (t--)
    {
        int n, m;
        cin >> n >> m;

        int tot_sum = 0, min_abs = 100, nr_neg = 0, a[10][10]{};
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < m; ++j)
            {
                cin >> a[i][j];

                tot_sum += abs(a[i][j]);
                min_abs = min(min_abs, abs(a[i][j]));
                nr_neg += a[i][j] < 0;
            }
        }

        cout << tot_sum - 2 * (nr_neg & 1) * min_abs << "\n";
    }
}


// Also see https://codeforces.com/problemset/problem/302/C (supposedly a harder version of this problem :o)
