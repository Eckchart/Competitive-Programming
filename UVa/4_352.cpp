#include <cstring>
#include <iostream>
using namespace std;
const short row[] = {-1, -1, 0, 1, 1,  1,  0, -1};
const short col[] = { 0,  1, 1, 1, 0, -1, -1, -1};
short n;
bool is_visited[30][30];
char Graph[30][30];


inline bool is_in_graph(const short &i, const short &j)
{
    return i >= 1 && i <= n && j >= 1 && j <= n;
}


void DFS(short x, short y)
{
    is_visited[x][y] = 1;
    for (short i = 0; i < 8; ++i)
    {
        short new_x = x + row[i];
        short new_y = y + col[i];
        if (is_in_graph(new_x, new_y) && Graph[new_x][new_y] == '1' &&
            !is_visited[new_x][new_y])
        {
            DFS(new_x, new_y);
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short nr_image = 1;
    while (cin >> n)
    {
        short nr_eagles = 0;

        for (short i = 1; i <= n; ++i)
        {
            cin >> (Graph[i] + 1);
        }

        for (short i = 1; i <= n; ++i)
        {
            for (short j = 1; j <= n; ++j)
            {
                if (Graph[i][j] == '1' && !is_visited[i][j])
                {
                    ++nr_eagles;
                    DFS(i, j);
                }
            }
        }

        memset(is_visited, 0, sizeof is_visited);
        cout << "Image number " << nr_image++ << " contains " << nr_eagles << " war eagles.\n";
    }
}


// Note: So I guess it's mostly like the usual Fill (if it's about DFS) /
// Lee (if it's about BFS), when having a grid graph (i.e. a matrix), even
// if you consider the matrix/grid as a graph.
