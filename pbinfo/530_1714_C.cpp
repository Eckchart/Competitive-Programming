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
ifstream cin("pandora.in");
ofstream cout("pandora.out");
#endif
#define cin ::cin
#define cout ::cout
int N;


inline bool is_in_mat(const int i, const int j)
{
    return i >= 1 && i <= N && j >= 1 && j <= N;
}


void dfs(vector<vector<int>> &grid, const int i, const int j)
{
    grid[i][j] = 0;
    static const pi ds[] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};
    for (const auto &d : ds)
    {
        const int new_i = i + d.first, new_j = j + d.second;
        if (!is_in_mat(new_i, new_j) || grid[new_i][new_j] == 0)
        {
            continue;
        }
        dfs(grid, new_i, new_j);
    }
}


int main()
{
    int k, M;
    cin >> N >> k >> M;
    vector<vector<int>> grid(N + 1, vector<int>(N + 1));
    while (M--)
    {
        int x, y, c;
        cin >> x >> y >> c;
        grid[x][y] = c;
    }
    enum { line, col };
    vector<vector<int>> pref_dp[2];
    for (const auto dim : {line, col})
    {
        pref_dp[dim].resize(N + 1, vector<int>(N + 1));
    }
    for (int i = 1; i <= N; ++i)
    {
        for (int j = 1; j + 1 <= N; ++j)
        {
            pref_dp[line][i][j] = pref_dp[line][i][j - 1] + pref_dp[line][i - 1][j] - pref_dp[line][i - 1][j - 1] + (grid[i][j] == grid[i][j + 1]);
        }
    }
    for (int j = 1; j <= N; ++j)
    {
        for (int i = 1; i + 1 <= N; ++i)
        {
            pref_dp[col][i][j] = pref_dp[col][i][j - 1] + pref_dp[col][i - 1][j] - pref_dp[col][i - 1][j - 1] + (grid[i][j] == grid[i + 1][j]);
        }
    }

    auto get_subm_sum = [&](const vector<vector<int>> &pref, const pi &tl, const pi &br) -> int
    {
        return pref[br.first][br.second] - pref[br.first][tl.second - 1] - pref[tl.first - 1][br.second] + pref[tl.first - 1][tl.second - 1];
    };

    auto has_single_val = [&](const pi &tl, const pi &br) -> bool
    {
        return get_subm_sum(pref_dp[line], {tl.first + 1, tl.second}, {br.first - 1, br.second - 1}) == (k - 1) * (k - 2)
               && get_subm_sum(pref_dp[col], {tl.first, tl.second + 1}, {br.first - 1, br.second - 1}) == (k - 2) * (k - 1);
    };

    vector<pi> cands;
    for (int i = 1; i + k - 1 <= N; ++i)
    {
        for (int j = 1; j + k - 1 <= N; ++j)
        {
            if (min({grid[i][j], grid[i + k - 1][j], grid[i][j + k - 1], grid[i + k - 1][j + k - 1]}) && has_single_val({i, j}, {i + k - 1, j + k - 1})
                && max({grid[i][j], grid[i + k - 1][j], grid[i][j + k - 1], grid[i + k - 1][j + k - 1]}) < grid[i][j + 1])
            {
                cands.emplace_back(i, j);
            }
        }
    }
    sort(begin(cands), end(cands));
    for (const auto &cand : cands)
    {
        if (grid[cand.first][cand.second])
        {
            cout << cand.first << " " << cand.second << "\n";
            dfs(grid, cand.first, cand.second);
        }
    }
}
