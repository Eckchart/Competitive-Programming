#include <fstream>
#include <queue>
#include <utility>
using S = short;
using US = unsigned short;
using L = long;
const US nr_dirs = 4;
const S dx[] = {-1, 0, 1, 0},
        dy[] = {0, 1, 0, -1};
US n, m, p;
L nr_unvisited;
L A[202][202];
US B[202][202];
std::queue<std::pair<US, US>> Q;


void border()
{
    for (US i = 0; i <= n + 1; ++i)
    {
        A[i][0] = A[i][m + 1]= -1;
    }
    for (US j = 0; j <= m + 1; ++j)
    {
        A[0][j] = A[n + 1][j] = -1;
    }
}


void Lee(US x, US y, US d, US val)
{
    Q.push({x, y});

    while (!Q.empty())
    {
        std::pair<US, US> pos = Q.front();
        Q.pop();

        for (US i = 0; i < nr_dirs; ++i)
        {
            US new_line = pos.first + dx[i];
            US new_col = pos.second + dy[i];

            if (A[new_line][new_col] != -1 &&
                A[pos.first][pos.second] <= d &&
                B[new_line][new_col] != val)
            {
                A[new_line][new_col] = A[pos.first][pos.second] + 1;
                B[new_line][new_col] = val;
                Q.push({new_line, new_col});
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("paznici.in");
    fisierIN >> n >> m >> p;
    border();
    for (US i = 1; i <= n; ++i)
    {
        char line[200];
        fisierIN >> line;

        for (US j = 0; j < m; ++j)
        {
            switch (line[j])
            {
            case '#':
                A[i][j + 1] = -1;
                B[i][j + 1] = 1;
            }
        }
    }

    for (US i = 1, x, y, d, val; i <= p; ++i)
    {
        fisierIN >> x >> y >> d;
        val = i;
        A[x][y] = B[x][y] = 1;
        Lee(x, y, d, val);
    }

    for (US i = 1; i <= n; ++i)
    {
        for (US j = 1; j <= m; ++j)
        {
            if (A[i][j] == 0)
            {
                ++nr_unvisited;
            }
        }
    }

    std::ofstream fisierOUT("paznici.out");
    fisierOUT << nr_unvisited;
}


// ID: #884.