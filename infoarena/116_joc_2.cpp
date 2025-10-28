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
ifstream cin("joc.in");
ofstream cout("joc.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N, M;
    cin >> N >> M;

    enum { first_gicu, first_nicu };
    
    const int INF = 2e9;
    // dp[first_gicu][i][j] = maximum score we can get if 'g i c u' begins at (i, j).
    // dp[first_nicu][i][j] = minimum score we can get if 'n i c u' begins at (i, j).
    vector<vector<int>> dp[2];
    dp[first_gicu].resize(N + 1, vector<int>(M + 1, -INF));
    dp[first_nicu].resize(N + 1, vector<int>(M + 1, INF));
    vector<vector<int>> mat(N + 1, vector<int>(M + 1));
    // min_mat[i][j] = min{dp[first_nicu][q][r]}, (q, r) being an element of the submatrix (1, 1) - (i, j), *BESIDES* the element (i, j).
    // max_mat[i][j] = max{dp[first_gicu][q][r]}}, (q, r) being an element of the submatrix (1, 1) - (i, j), *BESIDES* the element (i, j).
    vector<vector<int>> min_mat(N + 1, vector<int>(M + 1, INF)), max_mat(N + 1, vector<int>(M + 1, -INF));
    for (int i = 1; i <= N; ++i)
    {
        for  (int j = 1; j <= M; ++j)
        {
            cin >> mat[i][j];
        }
    }
    dp[first_gicu][1][1] = -(dp[first_nicu][1][1] = -mat[1][1]);
    tie(min_mat[1][1], max_mat[1][1]) = tie(dp[first_nicu][1][1], dp[first_gicu][1][1]);
    array<int, 3> ans{-INF};
    for (int i = 1; i <= N; ++i)
    {
        for (int j = 1; j <= M; ++j)
        {
            if (pi{i, j} == pi{1, 1})
            {
                continue;
            }
            // Don't include element at position (i, j) in the matrices' update.
            tie(min_mat[i][j], max_mat[i][j]) = tie(min(min_mat[i - 1][j], min_mat[i][j - 1]), max(max_mat[i - 1][j], max_mat[i][j - 1]));

            dp[first_gicu][i][j] = mat[i][j] + min_mat[i][j];
            dp[first_nicu][i][j] = max_mat[i][j] - mat[i][j];
            if (dp[first_gicu][i][j] > ans[0])
            {
                ans = {dp[first_gicu][i][j], i, j};
            }

            // Now that we're done with dp updates, also include the element at position (i, j) in the matrices' update.
            tie(min_mat[i][j], max_mat[i][j]) = tie(min(min_mat[i][j], dp[first_nicu][i][j]), max(max_mat[i][j], dp[first_gicu][i][j]));
        }
    }
    cout << ans[0] << " " << ans[1] << " " << ans[2];
}
