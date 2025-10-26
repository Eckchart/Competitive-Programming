#include <fstream>  // std::ifstream, std::ofstream
#include <queue>  // std::queue<>, queue.empty(), queue.push(), queue.front(), queue.pop()
#include <utility>  // std::pair<>, std::make_pair()
#include <string.h>  // memcpy()
const unsigned nr_dirs = 4;
const int dx[] = { -1, 0, 1,  0 },
          dy[] = {  0, 1, 0, -1 };
/* 2 <= n, m <= 200;
 * 2 <= q <= 20.
 */
unsigned n, m, q;
int A[202][202];
int B[202][202]; 
std::queue<std::pair<unsigned, unsigned>> Q, end_positions;


struct Position
{
    unsigned lin, col;
} init_pos, end_pos;


void border()
{
    for (unsigned i = 0; i <= n + 1; ++i)
    {
        A[i][0] = A[i][m + 1] = -1;
    }
    for (unsigned j = 0; j <= m + 1; ++j)
    {
        A[0][j] = A[n + 1][j] = -1;
    }
}


int lee()
{
    std::pair<unsigned, unsigned> cur_init_pos = Q.front();
    if (A[cur_init_pos.first][cur_init_pos.second] == -1)
    {
        // Obvious, but very important...
        Q.pop();
        return -1;
    }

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
    std::pair<unsigned, unsigned> end_pos = end_positions.front();
    if (A[end_pos.first][end_pos.second] <= 0)
    {
        return -1;
    }
    // '+ 1' since we begin at 0 (with the initial position).
    return A[end_pos.first][end_pos.second] + 1;
}


// X = Y.
void copy(int X[][202], int Y[][202])
{
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= m; ++j)
        {
            X[i][j] = Y[i][j];
        }
    }
}


int main()
{
    std::ifstream fisierIN("abq.in");
    fisierIN >> n >> m;
    border();
    char cur_chr[200];
    for (unsigned i = 1; i <= n; ++i)
    {
        fisierIN >> cur_chr;
        for (unsigned j = 0; j < m; ++j)
        {
            if (cur_chr[j] == 'b')
            {
                A[i][j + 1] = -1;
            }
        }
    }
    // B = A.
    copy(B, A);
   // memcpy(B, A, sizeof A);

    fisierIN >> q;
    std::ofstream fisierOUT("abq.out");
    for (unsigned i = 0; i < q; ++i)
    {
        fisierIN >> init_pos.lin >> init_pos.col >>
                    end_pos.lin >> end_pos.col;
        Q.push(std::make_pair(init_pos.lin, init_pos.col));
        end_positions.push(std::make_pair(end_pos.lin, end_pos.col)); 
        fisierOUT << lee() << "\n";
        end_positions.pop();
        // A = B
        copy(A, B);
        //memcpy(A, B, sizeof B);
    }
    fisierIN.close();
    fisierOUT.close();

    return 0;
}

// Note: memcpy() is damn faaaaastt!! (probably)
// Note2: as you probably inferred, it works both with the
// copy() function and with the memcpy() function; not bad
// to have both options.


// ID: #3114.