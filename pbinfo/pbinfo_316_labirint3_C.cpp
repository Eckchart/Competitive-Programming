#include <fstream>
#include <utility>
#include <queue>
#include <algorithm>
#include <climits>
typedef short S;
typedef unsigned short US;
typedef unsigned long UL;
typedef long L;
const US nr_dirs = 4;
const S dl[] = {-1, 0, 1, 0},
        dc[] = {0, 1, 0, -1};
US n, m;
L min_tot_val = LONG_MAX;
std::queue<std::pair<const US, const US>> Q1, Q2;
L A1[1002][1002], A2[1002][1002];


void border()
{
    for (US i = 0; i <= n + 1; ++i)
    {
        A1[i][0] = A1[i][m + 1] = A2[i][0] = A2[i][m + 1] = -1;
    }
    for (US j = 0; j <= m + 1; ++j)
    {
        A1[0][j] = A1[n + 1][j] = A2[0][j] = A2[n + 1][j] = -1;
    }
}


void Lee1()
{
    while (!Q1.empty())
    {
        const std::pair<const US, const US> pos = Q1.front();
        Q1.pop();

        for (US i = 0; i < nr_dirs; ++i)
        {
            const US new_line = pos.first + dl[i];
            const US new_col = pos.second + dc[i];

            if (A1[new_line][new_col] == -'B')
            {
                Q2.push({new_line, new_col});
                A2[new_line][new_col] = A1[pos.first][pos.second] + 1;
            }
            if (A1[new_line][new_col] == 0 || A1[new_line][new_col] == -'B')
            {
                A1[new_line][new_col] = A1[pos.first][pos.second] + 1;
                Q1.push({new_line, new_col});
            }
        }
    }
}


void Lee2()
{
    while (!Q2.empty())
    {
        const std::pair<const US, const US> pos = Q2.front();
        Q2.pop();

        for (US i = 0; i < nr_dirs; ++i)
        {
            const US new_line = pos.first + dl[i];
            const US new_col = pos.second + dc[i];

            if (A2[new_line][new_col] == -'C')
            {
                A2[new_line][new_col] = A2[pos.first][pos.second] + 1;
                min_tot_val = std::min(min_tot_val, A2[new_line][new_col]);
            }

            if (A2[new_line][new_col] == 0)
            {
                A2[new_line][new_col] = A2[pos.first][pos.second] + 1;
                Q2.push({new_line, new_col});
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("labirint.in");
    fisierIN >> n >> m;
    border();
    for (US i = 1; i <= n; ++i)
    {
        char line[1000];
        fisierIN >> line;
        for (US j = 0; j < m; ++j)
        {
            switch (line[j])
            {
            case 'Z':
                A1[i][j + 1] = A2[i][j + 1] = -1;
                break;
            case 'C':
                A2[i][j + 1] = -'C';
                break;
            case 'B':
                A1[i][j + 1] = -'B';
                break;
            case 'A':
                A1[i][j + 1] = 1;
                Q1.push({i, j + 1});
            }
        }
    }

    Lee1();
    Lee2();

    std::ofstream fisierOUT("labirint.out");
    fisierOUT << min_tot_val;
}


// ID: #3375.