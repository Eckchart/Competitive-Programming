#include <iostream>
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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n, m;
    cin >> n >> m;

    char A[100][101];
    for (int i = 0; i < n; ++i)
    {
        cin >> A[i];
    }

    int nr_dels = 0;
    for (int col = 0; col < m; ++col)
    {
        vector<int> rows_changed_this_it;
        for (int row = 0; row < n - 1; ++row)
        {
            static vector<bool> found_diff(n);

            if (found_diff[row])
            {
                continue;
            }
            
            if (A[row][col] > A[row + 1][col])
            {
                for (const int &row : rows_changed_this_it)
                {
                    found_diff[row] = false;
                }
                ++nr_dels;
                break;
            }
            else if (A[row][col] < A[row + 1][col])
            {
                found_diff[row] = true;
                rows_changed_this_it.emplace_back(row);
            }
        }
    }

    cout << nr_dels;
}
