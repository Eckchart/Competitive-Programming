#include <iostream>
#include <cstring>
using namespace std;
char Graph[100][100];
bool is_visited[100][100];
short N;
const short row[] = {-1, 0, 1,  0};
const short col[] = { 0, 1, 0, -1};


inline bool is_in_graph(const short &x, const short &y)
{
    return x >= 0 && x < N && y >= 0 && y < N;
}


void DFS(short x, short y)
{
    is_visited[x][y] = 1;

    for (short i = 0; i < 4; ++i)
    {
        short new_x = x + row[i];
        short new_y = y + col[i];
        if (is_in_graph(new_x, new_y) && !is_visited[new_x][new_y]
            && (Graph[new_x][new_y] == 'x' || Graph[new_x][new_y] == '@'))
        {
            DFS(new_x, new_y);
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short T, case_nr = 0;
    cin >> T;

    while (T--)
    {
        short nr_alive_ships = 0;

        cin >> N;

        for (short i = 0; i < N; ++i)
        {
            cin >> Graph[i];
        }

        for (short i = 0; i < N; ++i)
        {
            for (short j = 0; j < N; ++j)
            {
                if (Graph[i][j] == 'x' && !is_visited[i][j])
                {
                    ++nr_alive_ships;
                    DFS(i, j);
                }
            }
        }

        memset(is_visited, 0, sizeof is_visited);
        cout << "Case " << ++case_nr << ": " << nr_alive_ships << "\n";
    }
}