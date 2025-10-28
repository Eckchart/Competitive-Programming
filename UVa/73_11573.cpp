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
const int MAX_DIM = 1e3;
const int dl[] = {-1, -1, 0, 1, 1, 1, 0, -1},
          dc[] = {0, 1, 1, 1, 0, -1, -1, -1};
char A[MAX_DIM][MAX_DIM + 1];
int r, c;
bitset<50> was_visited[MAX_DIM][MAX_DIM];
int val[MAX_DIM][MAX_DIM][50];


inline bool is_in_matrix(const int i, const int j)
{
    return 0 <= i && i < r && 0 <= j && j < c;
}


int get_res(const pii beg_pos, const pii end_pos)
{
    static int test_nr = -1;
    ++test_nr;
    
    deque<pii> poss;
    poss.emplace_front(beg_pos);
    was_visited[beg_pos.first][beg_pos.second][test_nr] = true;

    while (!poss.empty())
    {
        const pii cur_pos = poss.front();
        poss.pop_front();

        for (int i = 0; i < 8; ++i)
        {
            int new_line = cur_pos.first + dl[i];
            int new_col = cur_pos.second + dc[i];

            if (is_in_matrix(new_line, new_col))
            {
                int new_val = val[cur_pos.first][cur_pos.second][test_nr];
                if (A[cur_pos.first][cur_pos.second] == i + '0'
                    && (!was_visited[new_line][new_col][test_nr] || new_val < val[new_line][new_col][test_nr]))
                {
                    val[new_line][new_col][test_nr] = new_val;
                    poss.push_front({new_line, new_col});
                }
                else if (!was_visited[new_line][new_col][test_nr])
                {
                    val[new_line][new_col][test_nr] = ++new_val;
                    poss.push_back({new_line, new_col});
                }
                was_visited[new_line][new_col][test_nr] = true;
            }
        }
    }

    return val[end_pos.first][end_pos.second][test_nr];
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> r >> c;
    for (int i = 0; i < r; ++i)
    {
        cin >> A[i];
    }

    int n;
    cin >> n;

    while (n--)
    {
        pii beg_pos, end_pos;
        cin >> beg_pos.first >> beg_pos.second >> end_pos.first >> end_pos.second;
        --beg_pos.first, --beg_pos.second, --end_pos.first, --end_pos.second;

        cout << get_res(beg_pos, end_pos) << "\n";
    }
}
