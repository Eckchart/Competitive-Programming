#include <iostream>
#include <queue>
#include <utility>
const short dx[] = { -1, -1, 0, 1, 1,  1,  0, -1 },
            dy[] = {  0,  1, 1, 1, 0, -1, -1, -1 };
const unsigned short nr_dirs = 8;
unsigned short n;  // 1 <= n <= 9
short A[21][21];  // 2 * max(n) + 1 = 2 * 9 + 1 = 19; 19 + 2 = 21
std::queue<std::pair<unsigned short, unsigned short>> Q;


void border()
{
    for (unsigned short i = 0; i <= 2 * (n + 1); ++i)
    {
        A[i][0] = A[0][i] = A[i][2 * (n + 1)] = A[2 * (n + 1)][i] = -1;
    }
}


void lee()
{
    while (!Q.empty())
    {
        std::pair<unsigned short, unsigned short> cur_pos = Q.front();
        Q.pop();

        for (unsigned short i = 0; i < nr_dirs; ++i)
        {
            unsigned short new_line = cur_pos.first + dx[i];
            unsigned short new_col = cur_pos.second + dy[i];

            if (A[new_line][new_col] == 0)
            {
                A[new_line][new_col] = A[cur_pos.first][cur_pos.second] + 1;
                Q.push({ new_line, new_col });
            }
        }
    }
}


void display()
{
    for (unsigned short i = 1; i <= 2 * n + 1; ++i)
    {
        for (unsigned short j = 1; j <= 2 * n + 1; ++j)
        {
            std::cout << A[i][j] << " ";
        }
        std::cout << "\n";
    }
}


int main()
{
    std::cin >> n;
    Q.push({ n + 1, n + 1 });
    border();
    lee();
    A[n + 1][n + 1] = 0;
    display();
    return 0;
}


// ID: #1984.