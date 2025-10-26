#include <fstream>
#include <queue>
#include <utility>
typedef unsigned short US;
typedef unsigned long UL;
const US nr_dirs = 4;
const short dx[] = {-1, 0, 1,  0},
            dy[] = { 0, 1, 0, -1};
/* p = 1, 2;
 * 2 <= n, m <= 500;
 * 1 <= S <= 8;
 * 1 <= T < n * m;
 * 0 <= k, code values <= 9.999.
 */
US p;
// n lines, m columns.
US n, m;
UL T;
US L, C, k, S;
US mask, aux;
short A[501][501];
long B[502][502];
UL Smin = 0, nt = 0;
std::queue<std::pair<US, US>> Q;


void border()
{
    for (US i = 0; i <= n + 1; ++i)
    {
        B[i][0] = B[i][m + 1] = -1;
    }
    for (US j = 0; j <= m + 1; ++j)
    {
        B[0][j] = B[n + 1][j] = -1;
    }
}


std::pair<UL, UL> Lee()
{
    Q.push({L, C});

    while (!Q.empty())
    {
        std::pair<US, US> pos = Q.front();
        Q.pop();

        for (US i = 0; i < nr_dirs; ++i)
        {
            US new_line = pos.first + dx[i];
            US new_col = pos.second + dy[i];

            if (B[new_line][new_col] == 0)
            {
                B[new_line][new_col] = B[pos.first][pos.second] + 1;

                if (Smin != 0 && B[new_line][new_col] > Smin)
                {
                    break;
                }
                if (A[new_line][new_col] == -2)
                {
                    if (Smin == 0)
                    {
                        Smin = B[new_line][new_col];
                    }
                    ++nt;
                }

                Q.push({new_line, new_col});
            }
        }
    }
    return {Smin, nt};
}


int main()
{
    std::ifstream fisierIN("panda.in");
    fisierIN >> p;
    fisierIN >> n >> m >> T;
    
    fisierIN >> L >> C >> k >> S;
    mask = (1 << S) - 1;
    k &= mask;

    if (p == 1)
    {
        UL X = 0;
        for (US i = 0, a, b; i < T; ++i)
        {
            // don't need these when p = 1.
            fisierIN >> a >> b;
        }
        for (US i = 1; i <= n; ++i)
        {
            for (US j = 1; j <= m; ++j)
            {
                fisierIN >> A[i][j];
                aux = (A[i][j] & mask);
                if ((aux ^ k) == mask)
                {
                    ++X;
                }
            }
        }

        aux = A[L][C] & mask;
        if ((aux ^ k)  == mask)
        {
            --X;
        }

        std::ofstream fisierOUT("panda.out");
        fisierOUT << X;
    }

    else  // p = 2
    {
        border();
        
        for (US i = 0, a, b; i < T; ++i)
        {
            fisierIN >> a >> b;
            // i.e. put pens with food in queue, afterwards setting
            // the positions of these coordinates in the matrix A with -2.
            Q.push({a, b});
        }

        for (US i = 1; i <= n; ++i)
        {
            for (US j = 1; j <= m; ++j)
            {
                fisierIN >> A[i][j];

                aux = (A[i][j] & mask);
                // if we can't access this pen
                if ((aux ^ k) != mask)
                {
                    B[i][j] = -1;
                }
            }
        }
        
        while (!Q.empty())
        {
            A[Q.front().first][Q.front().second] = -2;
            Q.pop();
        }

        std::ofstream fisierOUT( "panda.out");
        const std::pair<UL, UL> output = Lee();
        fisierOUT << output.first << " " << output.second;
    }
}


// ID: #1134.