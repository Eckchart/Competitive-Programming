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

    int H, W, N, M;
    cin >> H >> W >> N >> M;

    vector<vector<int>> mat(H + 1, vector<int>(W + 1));
    unordered_set<int> rows_to_check, cols_to_check;
    rows_to_check.reserve(4 * H);
    cols_to_check.reserve(4 * W);
    rows_to_check.max_load_factor(0.25);
    cols_to_check.max_load_factor(0.25);
    while (N--)
    {
        int A, B;
        cin >> A >> B;

        mat[A][B] = 1;
        rows_to_check.emplace(A);
        cols_to_check.emplace(B);
    }
    while (M--)
    {
        int C, D;
        cin >> C >> D;

        mat[C][D] = -1;
    }

    vector<vector<bool>> added(H + 1, vector<bool>(W + 1));
    int res = 0;
    for (const int row : rows_to_check)
    {
        bool enc_bulb = false;
        static vector<int> last_cols;
            /* assert(last_cols.empty()); */
        for (int col = 1; col <= W + 1; ++col)
        {
            if (col == W + 1 || mat[row][col] == -1)
            {
                while (!last_cols.empty())
                {
                        /* assert(!added[row][last_cols.back()]); */
                    if (enc_bulb)
                    {
                        ++res;
                        added[row][last_cols.back()] = 1;
                    }
                    last_cols.pop_back();
                }

                enc_bulb = false;
            }
            else
            {
                last_cols.emplace_back(col);
                if (mat[row][col] == 1)
                {
                    enc_bulb = true;
                }
            }
        }
    }
    for (const int col : cols_to_check)
    {
        bool enc_bulb = false;
        static vector<int> last_rows;
            /* assert(last_rows.empty()); */
        for (int row = 1; row <= H + 1; ++row)
        {
            if (row == H + 1 || mat[row][col] == -1)
            {
                while (!last_rows.empty())
                {
                    if (enc_bulb && !added[last_rows.back()][col])
                    {
                        ++res;
                    }
                    last_rows.pop_back();
                }

                enc_bulb = false;
            }
            else
            {
                last_rows.emplace_back(row);
                if (mat[row][col] == 1)
                {
                    enc_bulb = true;
                }
            }
        }
    }

    cout << res;
}
