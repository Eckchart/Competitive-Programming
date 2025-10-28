#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


/* Top-Down DP:
vector<vector<int>> dp(l + 1, vector<int>(l + 1, -1));
('cutpoints' are the given points where we can cut the stick);
Called with: solve(1, l, cutpoints, dp).

int solve(int left, int right, const vector<int> &cutpoints, vector<vector<int>> &dp)
{
    // If a stick ends and begins at the same point, then obviously its length is 0,
    // and also there's obviously no point to cut the stick in the interval [left, right),
    // because if left = right, then that interval is the null set, I reckon.
    if (left == right)
    {
        return 0;
    }

    if (dp[left][right] != -1)
    {
        return dp[left][right];
    }

    int cur_best = 1e9;
    for (const int &cutpoint : cutpoints)
    {
        if (cutpoint >= right)
        {
            break;
        }

        if (cutpoint >= left)
        {
            cur_best = min(cur_best, solve(left, cutpoint, cutpoints, dp) + solve(cutpoint + 1, right, cutpoints, dp) + right - left + 1);
        }
    }

    if (cur_best == 1e9)
    {
        // If we haven't found any point to cut the stick in the interval [left, right),
        // then obviously and trivially the "price" for this interval will be 0, since
        // we did not cut anything, and we're looking for the minimum price if we cut
        // at certain points, i.e. there is no price or anything if we *don't* cut anything,
        // (i.e., we don't pay what we don't do) and we don't cut anything because we have
        // nothing left to cut (in this interval), no point where we were told that we should cut.
        cur_best = 0;
    }
    return dp[left][right] = cur_best;
}
*/


// A *much* more efficient Top-Down DP:
// I think that, whereas the other Top-Down DP memoisation array 'dp[i][j]' would
// signify the minimum price we could get from cutting the stick at the given points
// in the range [i, j) *only*, this version's 'dp[i][j]' signifies the minimum price
// we could get from using the given cutting points in the range [i, j] only (where
// 'i' is the index of the first cutting point in the given array, and 'j' is the last
// such one).

// 'cutpoints' is the given array of the points at which we can cut the stick.
// Called with 'solve(0, l, 0, n - 1, dp, cutpoints)'.
int solve(const int left, const int right, const int arr_left, const int arr_right, vector<vector<int>> &dp, const vector<int> &cutpoints)
{
    if (left == right || arr_left > arr_right)
    {
        return 0;
    }

    if (dp[arr_left][arr_right] != -1)
    {
        return dp[arr_left][arr_right];
    }

    int cur_best = 1e9;
    for (int k = arr_left; k <= arr_right; ++k)
    {
        cur_best = min(cur_best, solve(left, cutpoints[k], arr_left, k - 1, dp, cutpoints)
                                 + solve(cutpoints[k], right, k + 1, arr_right, dp, cutpoints)
                                 + right - left);
    }

    return dp[arr_left][arr_right] = cur_best;
}



int main()
{
    cin.sync_with_stdio(0);

    int l;
    while (cin >> l && l)
    {
        int n;
        cin >> n;
        
        vector<int> cutpoints(n);
        for (int &cutpoint : cutpoints)
        {
            cin >> cutpoint;
        }

        vector<vector<int>> dp(n, vector<int>(n, -1));
        cout << "The minimum cutting is " << solve(0, l, 0, n - 1, dp, cutpoints) << ".\n";
    }
}
