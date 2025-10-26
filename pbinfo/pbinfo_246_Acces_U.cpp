#include <fstream>
#include <queue>
#include <utility>
const unsigned short nr_dirs = 4;
const short dx[] = { -1, 0, 1, 0 },
            dy[] = { 0, 1, 0, -1 };
unsigned short n, m;  // 1 <= n, m <= 1.000
short A[1002][1002];
std::queue<std::pair<unsigned short, unsigned short>> Q;
std::pair<unsigned short, unsigned short> guard_pos;


void border()
{
    for (unsigned short i = 0; i <= n + 1; ++i)
    {
        A[i][0] = A[i][m + 1] = -1;
    }
    for (unsigned short j = 0; j <= m + 1; ++j)
    {
        A[0][j] = A[n + 1][j] = -1;
    }
}


void lee()
{
    while (!Q.empty())
    {
        std::pair<unsigned short, unsigned short> pos = Q.front();
        Q.pop();

        for (unsigned short i = 0; i < nr_dirs; ++i)
        {
            unsigned short new_line = pos.first + dx[i];
            unsigned short new_col = pos.second + dy[i];

            if (A[new_line][new_col] == 0)
            {
                A[new_line][new_col] = A[pos.first][pos.second] + 1;
                Q.push({ new_line, new_col });
            }
        }
    }
}


void write_output_to_file()
{
    std::ofstream fisierOUT("acces.out");
    for (unsigned short i = 1; i <= n; ++i)
    {
        for (unsigned short j = 1; j <= m; ++j)
        {
            if (i != guard_pos.first || j != guard_pos.second)
            {
                if (A[i][j] != 0)
                {
                    fisierOUT << A[i][j] << " ";
                }
                else
                {   
                    fisierOUT << -1 << " ";
                }
            }
            else
            {
                fisierOUT << 0 << " ";
            }
        }
        fisierOUT << "\n";
    }
}


int main()
{
    std::ifstream fisierIN("acces.in");
    fisierIN >> n >> m;
    border();
    char cur_line[1000];

    for (unsigned short i = 1; i <= n; ++i)
    {
        fisierIN >> cur_line;
        for (unsigned short j = 0; j < m; ++j)
        {
            if (cur_line[j] == '#')
            {
                A[i][j + 1] = -1;
            }
            else if (cur_line[j] == 'P')
            {
                Q.push({ i, j + 1 });
                // can also do:
                // guard_pos.first = i;
                // guard_pos.second = j + 1,
                // but this looks cooler.
                guard_pos = { i, j + 1 };
            }
        }
    }

    lee();
    write_output_to_file();
}


// ID: #866.