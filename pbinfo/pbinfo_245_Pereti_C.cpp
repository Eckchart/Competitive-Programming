#include <fstream>
#include <queue>
#include <utility>
typedef unsigned short US;
const US nr_dirs = 4;
const short dx[] = { -1, 0, 1,  0 },
            dy[] = {  0, 1, 0, -1 };
US m, n;  // 1 <= m, n <= 100
unsigned nr_visible_walls = 0;
short A[102][102];
bool B[101][101];
std::queue<std::pair<US, US>> Q;


inline bool is_wall(US nr, US bit)
{
    return nr & (1 << bit);
}


void border()
{
    for (US i = 0; i <= m + 1; ++i)
    {
        A[i][0] = A[i][n + 1] = -1;
    }
    for (US j = 0; j <= n + 1; ++j)
    {
        A[0][j] = A[m + 1][j] = -1;
    }
}


void fill(US x, US y)
{
    Q.push({ x, y });

    while (!Q.empty())
    {
        std::pair<US, US> pos = Q.front();
        Q.pop();

        for (US i = 0; i < nr_dirs; ++i)
        {
            US new_line = pos.first + dx[i];
            US new_col = pos.second + dy[i];

            // for i = 0, 1, 2, 3, we need to check if there is a
            // wall N, E, S, W, *respectively*, and since, for the
            // second parameter of 'is_wall', 3 corresponds to N,
            // 2 to E, 1 to S and 0 to W, we will have to do 3 - i,
            // instead of just i.
            if (is_wall(A[pos.first][pos.second], 3 - i))
            {
                ++nr_visible_walls;
            }
            else if (A[new_line][new_col] >= 0 && B[new_line][new_col] == 0)
            {
                B[new_line][new_col] = 1;
                Q.push({ new_line, new_col });
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("pereti.in");
    fisierIN >> m >> n;
    border();
    for (US i = 1; i <= m; ++i)
    {
        for (US j = 1; j <= n; ++j)
        {
            fisierIN >> A[i][j];
        }
    }

    bool ok1 = false, ok2 = false;

    for (US i = 1, j = 1; j <= n; ++j)
    {
        // if there isn't wall north.
        if (!is_wall(A[i][j], 3))
        {
            ok1 = true;
        }
        else
        {
            ++nr_visible_walls;
        }
        // if there isn't wall south.
        if (!is_wall(A[m][j], 1))
        {
            ok2 = true;
        }
        else
        {
            ++nr_visible_walls;
        }

        if (ok1 && B[i][j] == 0)
        {
            B[i][j] = 1;
            fill(i, j);
        }
        if (ok2 && B[m][j] == 0)
        {
            B[m][j] = 1;
            fill(m, j);
        }
        ok1 = ok2 = false;
    }

    for (US i = 1, j = 1; i <= m; ++i)
    {
        // if there isn't wall west.
        if (!is_wall(A[i][j], 0))
        {
            ok1 = true;
        }
        else
        {
            ++nr_visible_walls;
        }
        // if there isn't wall east.
        if (!is_wall(A[i][n], 2))
        {
            ok2 = true;
        }
        else
        {
            ++nr_visible_walls;
        }

        if (ok1 && B[i][j] == 0)
        {
            B[i][j] = 1;
            fill(i, j);
        }
        if (ok2 && B[i][n] == 0)
        {
            B[i][n] = 1;
            fill(i, n);
        }
        ok1 = ok2 = false;
    }

    std::ofstream fisierOUT("pereti.out");
    fisierOUT << nr_visible_walls;
}


/* So basically an input like
5 5
6 4 4 4 0
2 6 4 4 0
2 2 6 4 0
2 2 2 6 0
0 0 0 0 0
whose output, to my knowledge and understanding of the problem, should be 40
does *not* yield 40 with my algorithm, even though the algorithm gave 100
points on pbinfo, so thus I reckon there are 3? ways about this:
1. Either this particular input is considered WRONG, for some reason
   I cannot understand (i.e. I don't really get why this input would
   be considered wrong...)
2. Or, the evaluator (on the site) is *flawed* and does *not* have a test
   similar to this (kind) of input.
3. Or... weirdly, and probably the most correct, if you have something like:
   0 0
   8 0
   then the output will actually be 1, and not 2, because *actually* NOT
   both sides (of the wall) will get painted, only the one in which is
   the actual number, i.e. the cell in which we have 8!!!
*/


// ID: #2251.