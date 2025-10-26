#include <fstream>
#include <queue>
#include <utility>
typedef unsigned short def;
const def nr_dirs = 4;
const short dx[] = { -1, 0, 1,  0 },
            dy[] = {  0, 1, 0, -1 };
def n, m;  // 1 <= n, m <= 100
short A[102][102];
std::queue<std::pair<def, def>> Q;
def cur_nr_bright_points = 0, max_nr_bright_points = 0;


void border()
{
    for (def i = 1; i <= n + 1; ++i)
    {
        A[i][0] = A[i][m + 1] = -1;
    }
    for (def j = 1; j <= m + 1; ++j)
    {
        A[0][j] = A[n + 1][j] = -1;
    }
}


void fill()
{
    while (!Q.empty())
    {
        std::pair<def, def> pos = Q.front();
        Q.pop();

        for (def i = 0; i < nr_dirs; ++i)
        {
            def new_line = pos.first + dx[i];
            def new_col = pos.second + dy[i];

            if (A[new_line][new_col] == 0)
            {
                ++cur_nr_bright_points;
                A[new_line][new_col] = 2;
                Q.push({ new_line, new_col });
            }
        }
    }

    if (cur_nr_bright_points > max_nr_bright_points)
    {
        max_nr_bright_points = cur_nr_bright_points;
    }
    cur_nr_bright_points = 0;  // Resetting.
}


int main()
{
    std::ifstream fisierIN("foto.in");
    fisierIN >> n >> m;
    border();
    for (def i = 1; i <= n; ++i)
    {
        for (def j = 1; j <= m; ++j)
        {
            fisierIN >> A[i][j];
        }
    }
    for (def i = 1; i <= n; ++i)
    {
        for (def j = 1; j <= m; ++j)
        {
            if (A[i][j] == 0)
            {
                A[i][j] = 2;
                ++cur_nr_bright_points;
                Q.push({ i, j });
                fill();
            }
        }
    }

    std::ofstream fisierOUT("foto.out");
    fisierOUT << max_nr_bright_points;
}


// ID: #3220.