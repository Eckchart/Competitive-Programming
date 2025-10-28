#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N;
    cin >> N;

    vector<vector<int>> mat(N + 1, vector<int>(N + 1));
    for (int i = 1; i <= N; ++i)
    {
        for (int j = 1; j <= N; ++j)
        {
            cin >> mat[i][j];
        }
    }

    // cols_pref[i][j] = 1d pref. sum of column 'j', up to the element at line 'i'
    // (i.e., up to the element with position '(i, j)').
    vector<vector<int>> cols_pref(N + 1, vector<int>(N + 1));
    for (int col = 1; col <= N; ++col)
    {
        for (int line = 1; line <= N; ++line)
        {
            cols_pref[line][col] = cols_pref[line - 1][col] + mat[line][col];
        }
    }


    auto get_col_sum = [&](const int beg_line, const int end_line, const int col) -> int
    {
        return cols_pref[end_line][col] - cols_pref[beg_line - 1][col];
    };


    auto kadane = [&](const int i1, const int i2) -> int
    {
        int res = -2e9;
        for (int j = 1, sum = 0; j <= N; ++j)
        {
            // Ordering them like this also makes it work correctly in the case
            // that there are no positive elements in the "array".
            sum += get_col_sum(i1, i2, j);
            res = max(res, sum);
            sum = max(sum, 0);
        }

        return res;
    };


    int res = -2e9;
    for (int i1 = 1; i1 <= N; ++i1)
    {
        for (int i2 = i1; i2 <= N; ++i2)
        {
            res = max(res, kadane(i1, i2));
        }
    }

    cout << res << "\n";
}
