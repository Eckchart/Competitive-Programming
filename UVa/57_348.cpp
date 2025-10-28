#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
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
int N;


void print_parentheses(const int left, const int right, const vector<vector<int>> &split_point)
{
    static int matrix_nr = 1;
    
    if (left == right)
    {
        cout << "A" << matrix_nr++;
        return;
    }

    cout << "(";

    const int k = split_point[left][right];
    print_parentheses(left, k, split_point);
    cout << " x ";
    print_parentheses(k + 1, right, split_point);

    cout << ")";

    if (left == 0 && right == N - 1)  // Reset for next iteration.
    {
        matrix_nr = 1;
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    for (int CASE_NR = 1; cin >> N, N; ++CASE_NR)
    {
        vector<pii> A(N);
        for (int i = 0; i < N; ++i)
        {
            cin >> A[i].first >> A[i].second;
        }

        vector<vector<int>> dp(N, vector<int>(N, 0X3F3F3F3F)), split_point(N, vector<int>(N));
        for (int i = 0; i < N; ++i)
        {
            dp[i][i] = 0;
        }
        for (int length = 2; length <= N; ++length)
        {
            for (int left = 0; left < N - length + 1; ++left)
            {
                const int right = left + length - 1;
                for (int k = left; k < right; ++k)
                {
                    const int cur_cost = dp[left][k] + dp[k + 1][right] + A[left].first * A[k].second * A[right].second;
                    if (cur_cost < dp[left][right])
                    {
                        dp[left][right] = cur_cost;
                        split_point[left][right] = k;
                    }
                }
            }
        }

        cout << "Case " << CASE_NR << ": ";
        print_parentheses(0, N - 1, split_point);
        cout << "\n";
    }
}
