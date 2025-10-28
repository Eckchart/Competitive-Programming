#include <iostream>
#include <queue>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int dl[] = {-1, -1, 0, 1, 1, 1, 0, -1},
          dc[] = {0, 1, 1, 1, 0, -1, -1, -1};
int n, m;
int A[1000][1000];
 
 
inline bool is_in_matrix(const int &i, const int &j)
{
    return i >= 0 && i < n && j >= 0 && j < m;
}
 
 
void bfs(const pii &beg, const pii &end)
{
    queue<pii> Q;
    Q.emplace(beg);
 
    while (!Q.empty())
    {
        const pii pos = Q.front();
        Q.pop();
 
        for (int dir = 0; dir < 8; ++dir)
        {
            for (int mult = 1; ; ++mult)
            {
                const int new_line = pos.first + dl[dir] * mult;
                const int new_col = pos.second + dc[dir] * mult;
                
                if (!is_in_matrix(new_line, new_col) || A[new_line][new_col] == -1)
                {
                    break;
                }
 
                if (new_line == end.first && new_col == end.second)
                {
                    cout << A[pos.first][pos.second] << "\n";
                    return;
                }
 
                // If we encountered a new cell, we just do usual stuff, updating our distances, pushing
                // the cell's position onto the queue (enqueuing the cell's position), etc.
                if (A[new_line][new_col] == 0)
                {
                    A[new_line][new_col] = A[pos.first][pos.second] + 1;
                    Q.push({new_line, new_col});
                }
                // If we visited this cell before, via some other 'dir'ection, then we only have two cases:
                // either A[new_line][new_col] <= A[pos.first][pos.second], either
                // A[new_line][new_col] = A[pos.first][pos.second] + 1; I guess this takes a while to think
                // about and make sure it's true, but, anyway, in the first case it's obvious we shouldn't
                // continue anymore in this direction since if the current adjacent cell is <= to the current
                // cell, then all cells from the current adjacent cell up to the last valid position in the
                // current direction also have this value which we *CANNOT* improve via the current direction,
                // since we would do 'A[new_line][new_col] = A[pos.first][pos.second] + 1' which is > than
                // 'A[new_line][new_col] <= A[pos.first][pos.second]'; if we have the second case, then it is obivously
                // fine to traverse the adjacent cell, since we may not have traversed cells adjacent to the adjacent
                // cell with the current direction, and thus we may miss the optimal solution if we don't do this,
                // since we're supposed to traverse every cell with every of the 8 possible directions (for a total
                // complexity of O(8 * n * m)), (otherwise it fails for an input like:
                /* 1
                 * 4 3
                 * S..
                 * XX.
                 * ...
                 * ..F
                 * wherein it would output '3' instead of 2.)
                 */
                // Also note we don't need to *actually* do 'A[new_line][new_col] = A[pos.first][pos.second] + 1',
                // since it is alreaady equal to that value, we also don't need to enqueue {new_line, new_col},
                // since we had enqueued it previously, and thus obtained the optimal possible distances/values from
                // that position, we just need to "go through" {new_line, new_col} via the current direction and see
                // if we have some suboptimal distance on cells encountered via the current direction and update them
                // accordingly if we do.
                // The gist is, I reckon, we don't try to update, or even traverse anymore, cells beyond (and including)
                // A[new_line][new_col] if its value is <= to the current position's value, since it would be suboptimal,
                // but we do try the same thing if A[new_line][new_col] is 1 more than the current position's value, since
                // we may not have traversed these cells in the current direction (but in another one) and thus, by the example
                // above, it may be *GLOBABLLY OPTIMAL* that we traverse (and update accordingly) these cells in the current
                // direction.
                else if (A[pos.first][pos.second] + 1 != A[new_line][new_col])
                {
                    break;
                }
            }
        }
    }
 
    puts("-1");
}
 
 
int main()
{
    cin.sync_with_stdio(0);
    
    int t;
    cin >> t;
 
    while (t--)
    {
        cin >> n >> m;
        pii beg, end;
 
        for (int i = 0; i < n; ++i)
        {
            char line[1001];
            cin >> line;
 
            for (int j = 0; j < m; ++j)
            {
                A[i][j] = 0;

                switch (line[j])
                {
                case 'S':
                    beg = {i, j};
                    A[i][j] = 1;
                    break;
                case 'F':
                    end = {i, j};
                    break;
                case 'X':
                    A[i][j] = -1;
                }
            }
        }
 
        bfs(beg, end);
    }
} 
