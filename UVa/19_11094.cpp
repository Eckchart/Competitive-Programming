#include <iostream>
#include <algorithm>
#include <cstring>
#include <vector>
using namespace std;
const short dl[] = {-1, 0, 1, 0},
            dc[] = {0, 1, 0, -1};
int M, N;
pair<int, int> mijid;
char A[30][30], land;
bool is_visited[30][30], is_mijid_continent;
int cur_nr_regions;


inline bool is_in_matrix(const int &line)
{
    return line >= 0 && line < M;
}


inline int transformed(const int &col)
{
    if (col == -1)
    {
        return N - 1;
    }
    if (col == N)
    {
        return 0;
    }
    return col;
}


void dfs(const int &x, const int &y)
{
    if (x == mijid.first && y == mijid.second)
    {
        is_mijid_continent = true;
    }
    is_visited[x][y] = 1;
    ++cur_nr_regions;

    for (int i = 0; i < 4; ++i)
    {
        int new_line = x + dl[i];
        int new_col = transformed(y + dc[i]);

        if (is_in_matrix(new_line) && !is_visited[new_line][new_col] && A[new_line][new_col] == land)
        {
            dfs(new_line, new_col);
        }
    }
}


int main()
{
    cin.sync_with_stdio(0);

    while (cin >> M >> N)
    {
        for (int i = 0; i < M; ++i)
        {
            cin >> A[i];
        }
        cin >> mijid.first >> mijid.second;
        // I guess it's guaranteed that Mijid's position will be on land,
        // more specifically the region in which he currently resides.
        // We don't need to know what the water character is.
        land = A[mijid.first][mijid.second];

        int cur_max_regions = 0;
        for (int i = 0; i < M; ++i)
        {
            for (int j = 0; j < N; ++j)
            {
                if (A[i][j] == land && !is_visited[i][j])
                {
                    dfs(i, j);

                    if (!is_mijid_continent)
                    {
                        cur_max_regions = max(cur_max_regions, cur_nr_regions);
                    }
                    cur_nr_regions = 0;
                    is_mijid_continent = false;
                }
            }
        }

        cout << cur_max_regions << "\n";
        memset(is_visited, 0, sizeof is_visited);
    }
}
