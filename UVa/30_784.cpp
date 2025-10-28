#include <iostream>
#include <string>
#include <bitset>
using namespace std;
using pii = pair<int, int>;
const int dl[] = {-1, 0, 1, 0},
          dc[] = {0, 1, 0, -1};
bitset<1000> is_visited[80][80];


inline bool is_end_of_test_case(const string &line)
{
    char only_chr = '_';
    for (const char &chr : line)
    {
        if (chr != only_chr)
        {
            return false;
        }
    }

    return true;
}


inline bool is_wall(const string A[], const pii &coord)
{
    return A[coord.first][coord.second] != '*' && A[coord.first][coord.second] != ' ';
}


void dfs(const int &x, const int &y, string A[], const int &T)
{
    is_visited[x][y][T] = true;
    A[x][y] = '#';

    for (int i = 0; i < 4; ++i)
    {
        int new_line = x + dl[i];
        int new_col = y + dc[i];

        if (!is_wall(A, {new_line, new_col}) && !is_visited[new_line][new_col][T])
        { 
            dfs(new_line, new_col, A, T);
        }
    }
}


int main()
{
    cin.sync_with_stdio(0);

    int T;
    cin >> T;
    cin.ignore();

    while (T--)
    {
        string A[81];
        pii beg_coord;
        
        for (int line = 0; ; ++line)
        {
            getline(cin, A[line]);

            if (is_end_of_test_case(A[line]))
            {
                string sep_line = A[line];

                dfs(beg_coord.first, beg_coord.second, A, T);
                for (int cur_line = 0; cur_line < line; ++cur_line)
                {
                    cout << A[cur_line] << "\n";
                }
                cout << sep_line << "\n";

                break;
            }
            else if (beg_coord.first == 0)
            {
                const int col_beg_coord = A[line].find('*');
                if (col_beg_coord != A[line].npos)
                {
                    beg_coord = {line, col_beg_coord};
                }
            }
        }
    }
}


// So I guess dfs (flood fill) *is* sometimes faster than bfs (Lee) in practice, for
// certain problems....!
