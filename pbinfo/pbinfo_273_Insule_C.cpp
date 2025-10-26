#include <fstream>
#include <queue>
#include <utility>
#include <limits.h>  // SHRT_MIN
typedef unsigned short US;
const US nr_dirs = 4;
const short dx[] = {-1, 0, 1, 0},
            dy[] = {0, 1, 0, -1};
US n, m;
US cur_color;
// Lg has the meaning given in the problem's description.
short Lg = SHRT_MIN;
// output[1, 2, 3] is the fill part;
// output[0] is ignored.
US output[] = {0, 0, 0, 0};
short A[102][102];
bool B[102][102];
std::queue<std::pair<US, US>> Q;


bool is_contiguous_with_R(US i, US j)
{
    for (US q = 0; q < nr_dirs; ++q)
    {
        US new_line = i + dx[q];
        US new_col = j + dy[q];

        if (A[new_line][new_col] == 1)
        {
            return true;
        }
    }
    return false;
}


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


void fill(US a, US b)
{
    for (US i = 0; i < nr_dirs; ++i)
    {
        US new_line = a + dx[i];
        US new_col = b + dy[i];

        if (A[new_line][new_col] == cur_color && B[new_line][new_col] == 0)
        {
            B[new_line][new_col] = 1;
            fill(new_line, new_col);
        }
    }
}


void Lee()
{
    while (!Q.empty())
    {
        std::pair<US, US> pos = Q.front();
        Q.pop();
        // "Reset" current position to -1 if it is
        // contiguous with R (i.e. 1).
        // Important to check *before* doing any other actions.
        if (is_contiguous_with_R(pos.first, pos.second))
        {
            A[pos.first][pos.second] = -1;
        }

        for (US i = 0; i < nr_dirs; ++i)
        {
            US new_line = pos.first + dx[i];
            US new_col = pos.second + dy[i];

            if (A[new_line][new_col] <= 0)
            {
                // making sure we're getting the minimum bridge length here.
                if (A[pos.first][pos.second] - 1 > A[new_line][new_col] || 
                    A[new_line][new_col] == 0)
                {
                    A[new_line][new_col] = A[pos.first][pos.second] - 1;
                    Q.push({new_line, new_col});
                }
            }
            // If we've found a position contiguous with 'B' (i.e. 2), we check if
            // the value of the position is higher (higher, and not lower, because
            // the values (i.e. e.g. A[pos.first][pos.second]) are negative).
            else if (A[new_line][new_col] == 2 && A[pos.first][pos.second] > Lg)
            {
                Lg = A[pos.first][pos.second];
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("insule.in");
    fisierIN >> n >> m;
    // Border (needed (only) for Lee() function).
    border();
    // Read input.
    for (US i = 1; i <= n; ++i)
    {
        char s[100];
        fisierIN >> s;
        for (US j = 0; j < m; ++j)
        {
            A[i][j + 1] = s[j] - '0';
        }
    }

    for (US i = 1; i <= n; ++i)
    {
        for (US j = 1; j <= m; ++j)
        {
            if (B[i][j] == 0 && A[i][j] > 0)
            {
                // Get the value of the position's color.
                cur_color = A[i][j];
                // We've found another island, so add the corresponding number
                // of the island to the counter.
                ++output[cur_color];
                // Mark position where we found it as 1, so we won't go over
                // it again.
                B[i][j] = 1;
                fill(i, j);
            }
            else if (A[i][j] == 0 && is_contiguous_with_R(i, j))
            {
                Q.push({i, j});
                Lee();
            }
        }
    }

    std::ofstream fisierOUT("insule.out");

    // '-Lg' and not 'Lg' because the lengths of all the possible bridges are
    // negative, only making it positive when outputting the minimum one.
    fisierOUT << output[1] << " " << output[2] << " " << output[3] << " " << -Lg;
}


// ID: #1099.