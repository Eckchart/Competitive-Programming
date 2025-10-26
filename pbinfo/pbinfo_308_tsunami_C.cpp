#include <fstream>
#include <queue>
#include <utility>
typedef short S;
typedef unsigned short US;
typedef long L;
typedef unsigned long UL;
const US nr_dirs = 4;
const S dl[] = {-1, 0, 1, 0},
        dc[] = {0, 1, 0, -1};
/* 2 <= n, m <= 1.000;
 * 1 <= h <= 10;
 * 0 <= element of 2d array <= 1.000.
 */
US n, m, h;  // n lines, m columns
UL nr_flooded_areas = 0;
L A[1002][1002];
bool is_visited[1002][1002];
std::queue<std::pair<US, US>> Q;


void border()
{
    for (US i = 0; i <= n + 1; ++i)
    {
        A[i][0] = A[i][m + 1] = -1;
    }
    for (US j = 0; j <= m + 1; ++j)
    {
        A[0][j] = A[n + 1][j] = -1;
    }
}


// we're using, basically, a Lee algorithm, instead of a fill one
// (from my understanding of the algorithms, at least), even though
// the problem itself is tagged with the "fill" algorithm.
// Initially, I had tried doing it with the fill algorithm and got 80
// points; the failed tests would result in getting a stack overflow,
// but the Lee solution works just as well.
void Lee(US line, US col)
{
    Q.push({line, col});
    is_visited[line][col] = 1;

    while (!Q.empty())
    {
        std::pair<US, US> pos = Q.front();
        Q.pop();
        
        for (US i = 0; i < nr_dirs; ++i)
        {
            US new_line = pos.first + dl[i];
            US new_col = pos.second + dc[i];

            if (A[new_line][new_col] > 0 && A[new_line][new_col] < h &&
                !is_visited[new_line][new_col])
            {
                ++nr_flooded_areas;
                is_visited[new_line][new_col] = 1;
                Q.push({new_line, new_col});
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("tsunami.in");
    fisierIN >> n >> m >> h;
    border();
    for (US i = 1; i <= n; ++i)
    {
        for (US j = 1; j <= m; ++j)
        {
            fisierIN >> A[i][j];
        }
    }

    for (US i = 1; i <= n; ++i)
    {
        for (US j = 1; j <= m; ++j)
        {
            if (A[i][j] == 0 && !is_visited[i][j])
            {
                Lee(i, j);
            }
        }
    }

    std::ofstream fisierOUT("tsunami.out");
    fisierOUT << nr_flooded_areas;
}


// ID: #2235.
