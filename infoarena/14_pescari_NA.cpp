#include <fstream>
#include <queue>
#include <utility>
const unsigned nr_dirs = 8;
const int dx[] = { -1, -1, 0, 1, 1,  1,  0, -1 },
          dy[] = {  0,  1, 1, 1, 0, -1, -1, -1 };
/* 3 <= N, M <= 1.000;
 * 1 <= P <= 10.000;
 * P <= (N * M) / 2.
 */
unsigned N, M, P;
int A[1002][1002];
std::queue<std::pair<unsigned, unsigned>> Q, fishermen_pos;


void border()
{
    for (unsigned i = 0; i <= N + 1; ++i)
    {
        A[i][0] = A[i][M + 1] = -1;
    }
    for (unsigned j = 0; j <= M + 1; ++j)
    {
        A[0][j] = A[N + 1][j] = -1;
    }
}


void lee()
{
    border();

    while (!Q.empty())
    {
        std::pair<unsigned, unsigned> cur_pos = Q.front();
        Q.pop();

        for (unsigned i = 0; i < nr_dirs; ++i)
        {
            unsigned new_line = cur_pos.first + dx[i];
            unsigned new_col = cur_pos.second + dy[i];

            if (A[new_line][new_col] == 0)
            {
                A[new_line][new_col] = A[cur_pos.first][cur_pos.second] + 1;
                Q.push(std::make_pair(new_line, new_col));
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("pescari.in");
    fisierIN >> N >> M >> P;
    for (unsigned i = 1; i <= N; ++i)
    {
        for (unsigned j = 1; j <= M; ++j)
        {
            fisierIN >> A[i][j];
            if (A[i][j] == 2)
            {
                A[i][j] = 1;
                Q.push(std::make_pair(i, j));
                
            }
            else if (A[i][j] == 1)
            {
                fishermen_pos.push(std::make_pair(i, j));
                A[i][j] = 0;
            }
        }
    }

    lee();

    std::ofstream fisierOUT("pescari.out");
    for (unsigned k = 0; k < P; ++k)
    {
        std::pair<unsigned, unsigned> cur_pos = fishermen_pos.front();
        fishermen_pos.pop();

        fisierOUT << A[cur_pos.first][cur_pos.second] - 1 << "\n";
    }
    fisierOUT.close();
    return 0;
}


// done