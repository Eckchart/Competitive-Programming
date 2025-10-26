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
        int n, k;
        cin >> n >> k;

        vector<int> nrs(n * k);
        for (int &nr : nrs)
        {
            cin >> nr;
        }

        vector<vector<int>> arrs(k + 1, vector<int>(n + 1));
        int left = 0;
        for (int i = 1; i <= k; ++i)
        {
            for (int j = 1; j < (n + 1) / 2; ++j)
            {
                arrs[i][j] = nrs[left++];
            }
        }
        
        int right = n * k - 1;
        for (int i = 1; i <= k; ++i)
        {
            for (int j = n; j >= (n + 1) / 2; --j)
            {
                arrs[i][j] = nrs[right--];
            }
        }

        ll res = 0;
        for (int i = 1; i <= k; ++i)
        {
            res += arrs[i][(n + 1) / 2];
        }

        cout << res << "\n";
    }
}
