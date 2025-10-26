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

    int n, m, x, y;
    LL k;
    cin >> n >> m >> k >> x >> y;

    if (n == 1)
    {
        cout << k / m + !!(k % m) << " " << k / m << " " << k / m + (y <= k % m);
    }
    else
    {
        auto get_min_all = [&]() -> LL
        {
            LL left = 0, right = k, mid;
            while (left <= right)
            {
                mid = (left + right) / 2;

                if (mid <= (k / m + n - 2) / (2 * (n - 1)))
                {
                    left = mid + 1;
                }
                else
                {
                    right = mid - 1;
                }
            }

            return right;
        };
        
        LL min_val = get_min_all();
        vector<vector<LL>> mat(n + 1, vector<LL>(m + 1, 2 * min_val - 1));
        mat[1].assign(m + 1, min_val);
        mat[n].assign(m + 1, min_val);

        LL max_val = 2 * min_val - 1 - (min_val - 1) * (n <= 2), rem = k - (m * (2 * min_val * (n - 1) - n + 2));
        // Bottom to top.
        for (int i = n - 1; i >= 1 && rem; --i)
        {
            for (int j = 1; j <= m && rem; ++j)
            {
                max_val = max(max_val, ++mat[i][j]);
                --rem;
            }
        }
        // Top to bottom.
        for (int i = 2; i <= n && rem; ++i)
        {
            for (int j = 1; j <= m && rem; ++j)
            {
                max_val = max(max_val, ++mat[i][j]);
                --rem;
            }
        }

        cout << max_val << " " << min_val << " " << mat[x][y];
    }
}
