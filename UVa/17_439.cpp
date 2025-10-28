#include <iostream>
#include <cstring>
#include <queue>
using namespace std;
const short dl[] = {-2, -1, 1, 2,  2,  1, -1, -2},
            dc[] = { 1,  2, 2, 1, -1, -2, -2, -1};
short A[10][10];
char col_beg, col_end;
short line_beg, line_end;


inline bool is_in_matrix(const short &i, const short &j)
{
    return i >= 1 && i <= 8 && j >= 1 && j <= 8;
}


void BFS(const short &x, const short &y)
{
    queue<pair<short, short>> elems;
    elems.push({x, y});

    while (!elems.empty())
    {
        pair<short, short> pos = elems.front();
        elems.pop();

        for (short i = 0; i < 8; ++i)
        {
            short new_line = pos.first + dl[i];
            short new_col = pos.second + dc[i];

            if (is_in_matrix(new_line, new_col))
            {
                if (new_line == line_beg && new_col == col_beg - 'a' + 1)
                {
                    continue;
                }
                // End position.
                if (new_line == line_end && new_col == col_end - 'a' + 1)
                {
                    cout << "To get from " << col_beg << line_beg << " to " << col_end << line_end << " takes " << A[pos.first][pos.second] + 1 << " knight moves.\n";
                    return;
                }
                if (A[new_line][new_col] == 0)
                {
                    A[new_line][new_col] = A[pos.first][pos.second] + 1;
                    elems.push({new_line, new_col});
                }
            }
        }
    }
}


int main()
{
    cin.sync_with_stdio(0);

    while (cin >> col_beg >> line_beg >> col_end >> line_end)
    {
        if (line_beg == line_end && col_beg == col_end)
        {
            cout << "To get from " << col_beg << line_beg << " to " << col_end << line_end << " takes 0 knight moves.\n";
            memset(A, 0, sizeof A);
            continue;
        }

        BFS(line_beg, col_beg - 'a' + 1);

        memset(A, 0, sizeof A);
    }
}
