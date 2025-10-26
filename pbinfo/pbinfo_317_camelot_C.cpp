#include <fstream>
#include <queue>
#include <utility>
#include <algorithm>
#include <climits>
typedef short S;
typedef unsigned short US;
typedef long L;
typedef unsigned long UL;
const US nr_dirs = 8;
const S dx[] = {1, 2, 2, 1, -1, -2, -2, -1},
        dy[] = {-2, -1, 1, 2, 2, 1, -1, -2};
S p, n, m, k;
L A[1002][1002];
L min_val = LONG_MAX, max_val = 0;
std::queue<std::pair<S, S>> Q;


inline bool is_in_matrix(S& i, S& j)
{
    return i >= 1 && i <= m && j >= 1 && j <= n;
}


void Lee()
{
    // while we haven't found all the knights.
    while (k)
    {
        std::pair<S, S> pos = Q.front();
        Q.pop();

        for (US i = 0; i < nr_dirs; ++i)
        {
            S new_line = pos.first + dx[i];
            S new_col = pos.second + dy[i];

            if (is_in_matrix(new_line, new_col))
            {
                if (A[new_line][new_col] == 0)
                {
                    A[new_line][new_col] = A[pos.first][pos.second] + 1;
                    Q.push({new_line, new_col});
                }
                else if (A[new_line][new_col] == -1)
                {
                    --k;
                    A[new_line][new_col] = A[pos.first][pos.second] + 1;
                    min_val = std::min(min_val, A[new_line][new_col]);
                    max_val = std::max(max_val, A[new_line][new_col]);
                    Q.push({new_line, new_col});
                }
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("camelot.in");
    fisierIN >> p >> m >> n >> k;
    US xc, yc;
    fisierIN >> xc >> yc;
    // castle pos
    Q.push({xc, yc});

    for (US i = 1, x, y; i <= k; ++i)
    {
        fisierIN >> x >> y;
        // knights marked with -1.
        A[x][y] = -1;
    }

    Lee();
    std::ofstream fisierOUT("camelot.out");
    if (p == 1)
    {
        fisierOUT << min_val;
    }
    else
    {
        fisierOUT << max_val;
    }
}


// ID: #3375.