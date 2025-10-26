#include <iostream>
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
#include <cctype>
#include <cstring>
#include <cmath>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int dl[] = {-1, 0, 1, 0},
          dc[] = {0, 1, 0, -1};
char A[500][501];
int n, m, k;
bitset<500> was_visited[500];


inline bool is_in_grid(const pii &cell)
{
    return cell.first >= 0 && cell.first < n
           && cell.second >= 0 && cell.second < m;
}


void dfs(const pii &cell)
{
    if (k == 0)
    {
        return;
    }
    
    was_visited[cell.first][cell.second] = true;

    for (int i = 0; i < 4 && k; ++i)
    {
        int new_line = cell.first + dl[i];
        int new_col = cell.second + dc[i];

        if (is_in_grid({new_line, new_col}) && !was_visited[new_line][new_col]
            && A[new_line][new_col] == '.')
        {
            dfs({new_line, new_col});
        }
    }

    if (k)
    {
        A[cell.first][cell.second] = 'X';
        --k;
    }
    else
    {
        return;
    }
}


int main()
{
    cin.sync_with_stdio(0);

    cin >> n >> m >> k;

    for (int i = 0; i < n; ++i)
    {
        cin >> A[i];
    }

    pii free_pos;
    bool found = false;
    for (int i = 0; i < n && !found; ++i)
    {
        for (int j = 0; j < m && !found; ++j)
        {
            if (A[i][j] == '.')
            {
                free_pos = {i, j};
                found = true;
            }
        }
    }

    dfs(free_pos);

    for (int i = 0; i < n; ++i)
    {
        cout << A[i] << "\n";
    }
}
