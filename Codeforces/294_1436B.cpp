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

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        bitset<100> is_1;
        is_1[0] = is_1[1] = 1;
        for (int i = 0; 2 * i < n - 3 * (n % 2); )
        {
            for (int j = 0; j < 2; ++j)
            {
                for (int k = 0; k < n; ++k)
                {
                    cout << is_1[k] << " ";
                }
                cout << "\n";
            }
            ++i;
            is_1[2 * i] = is_1[2 * i + 1] = (is_1[2 * i - 1] = is_1[2 * i - 2] = 0) + 1;
        }
        if (n % 2)
        {
            is_1[n - 1] = 1;
            // If n is odd, last 3 lines will be like:
            // 0 0 0 0 ... 1 1 1
            // 0 0 0 0 ... 1 1 1
            // 0 0 0 0 ... 1 1 1
            // which is still fine because they won't affect (and won't be affected by)
            // any other line/column, and thus the sum of the last 3 lines and columns will
            // be 3, which is still a prime.
            for (int j = 0; j < 3; ++j)
            {
                for (int k = 0; k < n; ++k)
                {
                    cout << is_1[k] << " ";
                }
                cout << "\n";
            }
        }
    }
}
