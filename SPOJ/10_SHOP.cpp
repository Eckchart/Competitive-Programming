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
const int dl[] = {-1, 0, 1, 0},
          dc[] = {0, 1, 0, -1};
const int INF = 0x3f3f3f3f;
// n - nr. lines, m - nr. columns.
int n, m;
char A[25][26];
pii start_pos, end_pos;


inline bool is_in_grid(const int i, const int j)
{
    return i >= 0 && i < n && j >= 0 && j < m;
}


int Dijkstra()
{
    priority_queue<pair<int, pii>, vector<pair<int, pii>>, greater<pair<int, pii>>> unmarked_nodes;
    unmarked_nodes.push({0, start_pos});
    vector<vector<int>> shortest_dist(n, vector<int>(m, INF));
    shortest_dist[start_pos.first][start_pos.second] = 0;

    while (true)
    {
        const int dist_from_start = unmarked_nodes.top().first;
        const pii cur_pos = unmarked_nodes.top().second;
        unmarked_nodes.pop();
        
        if (cur_pos == end_pos)
        {
            return dist_from_start;
        }
        if (dist_from_start != shortest_dist[cur_pos.first][cur_pos.second])
        {
            continue;
        }

        for (int i = 0; i < 4; ++i)
        {
            pii new_pos = {cur_pos.first + dl[i], cur_pos.second + dc[i]};

            if (!is_in_grid(new_pos.first, new_pos.second) || A[new_pos.first][new_pos.second] == 'X')
            {
                continue;
            }

            if (A[new_pos.first][new_pos.second] == 'D')
            {
                unmarked_nodes.push({dist_from_start, new_pos});
                continue;
            }

            const int weight = A[new_pos.first][new_pos.second] - '0';
            if (dist_from_start + weight < shortest_dist[new_pos.first][new_pos.second])
            {
                shortest_dist[new_pos.first][new_pos.second] = dist_from_start + weight;
                unmarked_nodes.push({shortest_dist[new_pos.first][new_pos.second], new_pos});
            }
        }
    }

    assert(false);
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    while (cin >> m >> n, n)
    {
        for (int i = 0; i < n; ++i)
        {
            cin >> A[i];

            for (int j = 0; j < m; ++j)
            {
                if (A[i][j] == 'S')
                {
                    start_pos = {i, j};
                }
                else if (A[i][j] == 'D')
                {
                    end_pos = {i, j};
                }
            }
        }

        cout << Dijkstra() << "\n";
    }
}
