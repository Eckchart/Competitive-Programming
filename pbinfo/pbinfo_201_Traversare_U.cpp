#include <fstream>
#include <queue>
#include <utility>
constexpr unsigned nr_dirs = 4;
// N, E, S, W; see bottom.
constexpr int dx[] = { -1, 0, 1,  0 },
              dy[] = {  0, 1, 0, -1 };
unsigned n, m;  // 1 <= n, m <= 1.000
long A[1002][1002];
// way easier if we make the queue have a global scope,
// rather than have the scope of the lee() function.
std::queue<std::pair<unsigned, unsigned>> Q;


inline void border()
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


long lee()
{
    // this basically means, `while we don't get to the last line of the
    // matrix, execute these commands (i.e. those in the 'while' block)`.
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

    long min = 0;
    for (unsigned j = 1; j <= m; ++j)
    {
        if ((A[n][j] > 0) && (!min || A[n][j] < min))
        {
            min = A[n][j];
        }
    }
    return min;
}


int main()
{
    std::ifstream fisierIN("traversare.in");
    fisierIN >> n >> m;
    border();
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= m; ++j)
        {
            fisierIN >> A[i][j];

            if (i == 1 && A[i][j] == 0)
            {
                Q.push(std::make_pair(i, j));
                // first position has value 1, not 0.
                A[i][j] = 1;
            }
            // unexpected problems occur if we leave an invalid
            // position marked as '1', rather than '-1'.
            else if (A[i][j] == 1)
            {
                A[i][j] = -1;
            }
        }
    }
    fisierIN.close();

    std::ofstream fisierOUT("traversare.out");
    fisierOUT << lee();
    fisierOUT.close();
    return 0;
}

// The problem was that, for certain inputs, you needed to be able to
// go north as well (i.e. to have 4 directions), which you didn't, ergo
// the 80 points problem.
// (Example) Input for which the program fails
// if it has only 3 directions:
/*
6 10
1 0 1 1 1 1 1 1 1 1
1 0 1 0 0 0 1 0 0 0
1 0 1 0 1 0 1 0 1 0
1 0 0 0 1 0 0 0 1 0
1 1 1 1 1 1 1 0 1 0
1 1 1 1 1 1 1 1 1 0
*/
// (i.e. it outputs 0 (incorrect) if it has 3 directions,
// but 22 (correct) if it has 4 directions.)


// ID: #883.