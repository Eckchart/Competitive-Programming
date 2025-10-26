#include <iostream>
using namespace std;
using pii = pair<int, int>;
const int dl[] = {-1, 0, 1, 0},
          dc[] = {0, 1, 0, -1};
int n, m;
char A[51][51];
bool is_visited[50][50];


inline bool is_in_matrix(const int &i, const int &j)
{
    return i >= 0 && i < n && j >= 0 && j < m;
}


void dfs(const pii &cur_pos, const pii &last_pos, const char &chr)
{
    is_visited[cur_pos.first][cur_pos.second] = true;

    for (int i = 0; i < 4; ++i)
    {
        int new_line = cur_pos.first + dl[i];
        int new_col = cur_pos.second + dc[i];

        if (is_in_matrix(new_line, new_col) && A[new_line][new_col] == chr)
        {
            if (is_visited[new_line][new_col]
                && !(new_line == last_pos.first && new_col == last_pos.second))
            {
                cout << "Yes";
                exit(0);
            }
            if (!is_visited[new_line][new_col])
            {
                dfs({new_line, new_col}, cur_pos, chr);
            }
        }
    }
}


int main()
{
    cin.sync_with_stdio(0);

    cin >> n >> m;

    for (int i = 0; i < n; ++i)
    {
        cin >> A[i];
    }

    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            if (!is_visited[i][j])
            {
                dfs({i, j}, {i, j}, A[i][j]);
            }
        }
    }

    cout << "No";
}