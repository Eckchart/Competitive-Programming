#include <fstream>
#include <queue>
#include <utility>
const unsigned short nr_dirs = 4;
const short dx[] = { -1, 0, 1,  0 },
            dy[] = {  0, 1, 0, -1 };
unsigned short n;  // 2 <= n <= 100
unsigned short last_nr = 0;
short A[102][102];
// mark visited positions
bool B[102][102];
std::queue<std::pair<unsigned short, unsigned short>> Q;


void border()
{
    for (unsigned short i = 0; i <= n + 1; ++i)
    {
        A[i][0] = A[0][i] = A[n + 1][i] = A[i][n + 1] = -1;
    }
}


void fill(unsigned short nr)
{
    while (!Q.empty())
    {
        std::pair<unsigned short, unsigned short> pos = Q.front();
        Q.pop();

        for (unsigned short i = 0; i < nr_dirs; ++i)
        {
            unsigned short new_line = pos.first + dx[i];
            unsigned short new_col = pos.second + dy[i];

            if (A[new_line][new_col] == 1 && B[new_line][new_col] == 0)
            {
                A[new_line][new_col] = nr;
                B[new_line][new_col] = 1;
                Q.push({ new_line, new_col });
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("grupuri.in");
    fisierIN >> n;
    for (unsigned short i = 1; i <= n; ++i)
    {
        for (unsigned short j = 1; j <= n; ++j)
        {
            fisierIN >> A[i][j];
        }
    }
    fisierIN.close();
    border();

    for (unsigned short i = 1; i <= n; ++i)
    {
        for (unsigned short j = 1; j <= n; ++j)
        {
            if (A[i][j] == 1 && B[i][j] == 0)
            {
                Q.push({ i, j });
                // Note: beginning with 'last_nr' from 1 and doing
                // last_nr++ basically means only the element on the
                // position of the current 'i' and 'j' gets the value
                // of 'last_nr', while the other (in the fill function)
                // all will get the value of 'last_nr + 1'!

                // Not hard to see doing it like this yields correct results.
                fill(++last_nr);
            }
        }
    }

    std::ofstream fisierOUT("grupuri.out");
    fisierOUT << last_nr;
    fisierOUT.close();
    return 0;
}


// ID: #1507.