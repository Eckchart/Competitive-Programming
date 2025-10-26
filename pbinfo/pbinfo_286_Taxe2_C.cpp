#include <fstream>
#include <queue>
#include <cstring>
#include <utility>
typedef unsigned short US;
const US nr_dirs = 4;
const short dx[] = {-1, 0, 1, 0},
            dy[] = {0, 1, 0, -1};
/* 3 <= N <= 100;
 * 1 <= S <= 10.000.
 */
US N, S;
US min_tax;
short A[102][102], B[102][102];
bool C[102][102];
std::queue<std::pair<US, US>> Q;


void border()
{
    for (US i = 0; i <= N + 1; ++i)
    {
        A[i][0] = A[0][i] = A[i][N + 1] = A[N + 1][i] = -1;
    }
}


US Lee(US a = 1, US b = 1)
{
    Q.push({a, b});
    C[a][b] = 1;
    
    while (!Q.empty())
    {
        std::pair<US, US> pos = Q.front();
        Q.pop();

        for (US i = 0; i < nr_dirs; ++i)
        {
            US new_line = pos.first + dx[i];
            US new_col = pos.second + dy[i];

            if (A[new_line][new_col] >= 0)
            {
                if (C[new_line][new_col] == 0)
                {
                    A[new_line][new_col] = A[pos.first][pos.second] + A[new_line][new_col];
                    C[new_line][new_col] = 1;
                    Q.push({new_line, new_col});
                }
                else if (A[pos.first][pos.second] + B[new_line][new_col] < A[new_line][new_col])
                {
                    A[new_line][new_col] = A[pos.first][pos.second] + B[new_line][new_col];
                    Q.push({new_line, new_col});
                }
            }
        }
    }
    return A[N][N];
}


int main()
{
    std::ifstream fisierIN("taxe2.in");
    fisierIN >> S >> N;
    border();
    for (US i = 1; i <= N; ++i)
    {
        for (US j = 1; j <= N; ++j)
        {
            fisierIN >> A[i][j];
            B[i][j] = A[i][j];
        }
    }
    
    std::ofstream fisierOUT("taxe2.out");
    min_tax = Lee();
    if (min_tax > S)
    {
        fisierOUT << -1;
    }
    else
    {
        fisierOUT << S - min_tax;
    }
}


// Mostly identical with UbuPH #1871. 


// ID: #1856.