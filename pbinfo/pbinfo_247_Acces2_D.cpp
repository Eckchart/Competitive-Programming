#include <fstream>
#include <queue>
#include <utility>
// 'def' -> default (i.e. default type)
typedef unsigned short def;
const def nr_dirs = 4;
const short dx[] = { -1, 0, 1,  0 },
            dy[] = {  0, 1, 0, -1 };
def n, m;  // 1 <= n, m <= 1.000
unsigned movable_firemen = 0;
unsigned nr_unserved_zones = 0;
short A[1002][1002];
std::queue<std::pair<def, def>> Q;


void border()
{
    for (def i = 0; i <= n + 1; ++i)
    {
        A[i][0] = A[i][m + 1] = -1;
    }
    for (def j = 0; j <= m + 1; ++j)
    {
        A[0][j] = A[n + 1][j] = -1;
    }
}


void fill1(def x, def y)
{
    while (!Q.empty())
    {
        std::pair<def, def> pos = Q.front();
        Q.pop();

        for (def i = 0; i < nr_dirs; ++i)
        {
            def new_line = pos.first + dx[i];
            def new_col = pos.second + dy[i];

            if (A[new_line][new_col] == 0 || A[new_line][new_col] == 'P')
            {
                if (A[new_line][new_col] == 'P')
                {
                    ++movable_firemen;
                }
                A[new_line][new_col] = 1;
                Q.push({ new_line, new_col });
            }
        }
    }
}


void fill2(def x, def y)
{
    Q.push({ x, y });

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
                A[new_line][new_col] = 1;
                Q.push({ new_line, new_col });
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("acces2.in");
    fisierIN >> n >> m;
    border();
    char cur_line[1000];
    for (def i = 1; i <= n; ++i)
    {
        fisierIN >> cur_line;
        for (def j = 0; j < m; ++j)
        {
            if (cur_line[j] == '#')
            {
                A[i][j + 1] = -1;
            }
            else if (cur_line[j] == 'P')
            {
                A[i][j + 1] = 'P';
            }
        }
    }
    for (def i = 1; i <= n; ++i)
    {
        for (def j = 1; j <= m; ++j)
        {
            if (A[i][j] == 'P')
            {
                A[i][j] = 1;
                Q.push({ i, j });
                fill1(i, j);
            }
        }
    }
    for (def i = 1; i <= n; ++i)
    {
        for (def j = 1; j <= m; ++j)
        {
            if (A[i][j] == 0)
            {
                A[i][j] = 1;
                ++nr_unserved_zones;
                fill2(i, j);
            }
        }
    }

    std::ofstream fisierOUT("acces2.out");
    if (movable_firemen >= nr_unserved_zones)
    {
        fisierOUT << nr_unserved_zones;
    }
    else
    {
        fisierOUT << movable_firemen + 2 * (nr_unserved_zones - movable_firemen);
    }
}

// No idea, really, (or not much of an idea) with
// what was wrong with the previous program...


// ID: #869.