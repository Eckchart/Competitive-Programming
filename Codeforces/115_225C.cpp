#include <iostream>
#include <vector>
#include <cassert>
#include <cstring>
#include <algorithm>
using namespace std;
int n, m, x, y;
int nr_dots[1000];
int dp[1000][1001][3];


int solve(const int &cur_col, const int &cur_width, const int &last_option)
{
    if (cur_col == m)
    {
        if (x <= cur_width)
        {
            return 0;
        }
        // If we get here, then that just means the current width is < x,
        // since we always check that the current width be <= y in our conditions,
        // but we can't really know if it's going to be >= x until we get to the
        // end of the *LAST* segment/width, *SINCE*, if for some non-last segment
        // we choose to end it at some point (i.e. at some column), in our conditions
        // we only actually end it iff its current width *so far* is >= x, otherwise
        // we just don't "go down that path" since it wouldn't comply with the given
        // constraints of the problem.
        return 1e6;  // invalid case!!!
    }

    int &res = dp[cur_col][cur_width][last_option];

    if (res != -1)
    {
        return res;
    }
    else
    {
        res = 1e6;
    }

    // If the current column is 0, then we should try both painting the first column black or white,
    // since we don't know which one may bring us the maximum value.
    // CHOOSE OPTION 0, I.E. DOTS.
    if (cur_col == 0 || (last_option == 0 && cur_width + 1 <= y) || (last_option == 1 && cur_width >= x))
    {
        res = min(res, nr_dots[cur_col] + solve(cur_col + 1, last_option == 0 ? cur_width + 1 : 1, 0));
    }
    if (cur_col == 0 || (last_option == 1 && cur_width + 1 <= y) || (last_option == 0 && cur_width >= x))
    {
        res = min(res, n - nr_dots[cur_col] + solve(cur_col + 1, last_option == 1 ? cur_width + 1 : 1, 1));
    }

    return res;
}


int main()
{
    memset(dp, -1, sizeof dp);
    
    cin.sync_with_stdio(0);

    cin >> n >> m >> x >> y;

    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            char pixel;
            cin >> pixel;

            nr_dots[j] += pixel == '.';
        }
    }

    cout << solve(0, 0, 2);
}

