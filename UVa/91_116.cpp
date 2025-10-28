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
int m, n;


inline int pos(const int line)
{
    if (line == 0)
    {
        return m;
    }
    if (line == m + 1)
    {
        return 1;
    }
    return line;
}


void BUILD_OUTPUT(const int i, const int j, vector<int> &res, const vector<vector<int>> &dp)
{
    res.emplace_back(i);
    if (j == n)
    {
        return;
    }

    pii choices[3];
    choices[0] = {dp[i][j + 1], i};
    choices[1] = {dp[pos(i + 1)][j + 1], pos(i + 1)};
    choices[2] = {dp[pos(i - 1)][j + 1], pos(i - 1)};
    sort(choices, choices + 3, [](const pii &choice1, const pii &choice2)
    {
        return choice1.second < choice2.second;
    });
    const int min_choice = min_element(choices, choices + 3)->first;
    for (const pii &choice : choices)
    {
        if (choice.first == min_choice)
        {
            BUILD_OUTPUT(choice.second, j + 1, res, dp);
            return;
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    while (cin >> m >> n)
    {
        vector<vector<int>> mat(m + 1, vector<int>(n + 1)), dp(m + 1, vector<int>(n + 1));
        for (int i = 1; i <= m; ++i)
        {
            for (int j = 1; j <= n; ++j)
            {
                cin >> mat[i][j];
            }
            dp[i][n] = mat[i][n];
        }

        // DP from right to left.
        for (int j = n - 1; j >= 1; --j)
        {
            for (int i = 1; i <= m; ++i)
            {
                dp[i][j] = mat[i][j] + min({dp[i][j + 1], dp[pos(i + 1)][j + 1], dp[pos(i - 1)][j + 1]});
            }
        }
        int min_res = 2e9;
        for (int i = 1; i <= m; ++i)
        {
            min_res = min(min_res, dp[i][1]);
        }

        vector<int> res;
        for (int i = 1; i <= m; ++i)
        {
            if (dp[i][1] == min_res)
            {
                BUILD_OUTPUT(i, 1, res, dp);
                break;
            }
        }

        for (int i = 0; i < n - 1; ++i)
        {
            cout << res[i] << " ";
        }
        cout << res.back() + "\n" << min_res << "\n";
    }
}
