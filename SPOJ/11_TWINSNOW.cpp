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

    int n;
    cin >> n;

    vector<array<int, 6>> snowflakes(n);
    for (auto &snowflake : snowflakes)
    {
        for (auto &arm_len : snowflake)
        {
            cin >> arm_len;
        }
        sort(begin(snowflake), end(snowflake));
    }
    sort(begin(snowflakes), end(snowflakes));

    for (int i = 0; i < n - 1; ++i)
    {
        bool eq = true;
        for (int j = 0; j < 6; ++j)
        {
            eq &= snowflakes[i][j] == snowflakes[i + 1][j];
        }
        if (eq)
        {
            cout << "Twin snowflakes found.";
            return 0;
        }
    }

    cout << "No two snowflakes are alike.";
}
