#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("joc13.in");
ofstream cout("joc13.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N, K;
    cin >> N >> K;
    vector<vector<int>> vals(3, vector<int>(N + 1));
    for (int i = 1; i <= 2; ++i)
    {
        for (int j = 1; j <= N; ++j)
        {
            cin >> vals[i][j];
        }
    }
    const int INF = 2e9;
    vector<vector<vector<int>>> cache(3, vector<vector<int>>(K + 1, vector<int>(N + 1, -INF)));

    auto solve = [&](auto &self, const int row, const int cons_cells, const int col) -> int
    {
        if (row == 2 && cons_cells == 1 && col == 1)
        {
            return vals[1][1] + vals[2][1];
        }
        if (cache[row][cons_cells][col] != -INF)
        {
            return cache[row][cons_cells][col];
        }
        int ans{-INF};
        if (cons_cells == 1)  // switched lines
        {
            int cur_max{-INF};
            for (int p = 2; p <= min(K, col); ++p)
            {
                cur_max = max(cur_max, self(self, 3 ^ row, p, col));
            }
            if (cur_max == -INF)
            {
                cur_max = 0;
            }
            ans = vals[row][col] + cur_max;
        }
        else  // 2 <= cons_cells <= col, didn't switch lines
        {
            ans = self(self, row, cons_cells - 1, col - 1) + vals[row][col];
        }
        return cache[row][cons_cells][col] = ans;
    };

    int ans{-INF};
    for (int cons_cells = 1; cons_cells <= min(N, K); ++cons_cells)
    {
        ans = max(ans, solve(solve, 2, cons_cells, N));
    }
    cout << ans;
}

// Note: Everything is indexed beginning from 1 as it's quite easier that way (since we have
// prefix sums and stuff).
