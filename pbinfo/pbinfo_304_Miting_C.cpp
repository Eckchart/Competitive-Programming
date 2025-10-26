#include <fstream>
#include <string>
#include <queue>
#include <utility>
#include <cstring>
#include <iostream>
typedef unsigned short US;
const US nr_dirs = 4;
const short dx[] = {-1, 0, 1, 0},
            dy[] = {0, 1, 0, -1};
/* p = 1, 2;
 * 2 <= n, m <= 60;
 * 2 <= nr_letters <= 10 (nr_letters = k in the
 * problem's description).
 */
US p, n, m;
std::string cuv;
short A[62][62];
std::queue<std::pair<US, US>> Q;
// or:
// char cuv[10];


void display(short Q[][62])
{
    for (US i = 1; i <= n; ++i)
    {
        for (US j = 1; j <= m; ++j)
        {
            std::cout << Q[i][j] << " ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}


// make sure this is correct.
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


void Lee()
{
    while (!Q.empty())
    {
        std::pair<US, US> pos = Q.front();
        Q.pop();

        for (US i = 0; i < nr_dirs; ++i)
        {
            US new_line = pos.first + dx[i];
            US new_col = pos.second + dy[i];

            if (A[new_line][new_col] == 0)
            {
                A[new_line][new_col] = A[pos.first][pos.second] + 1;
                Q.push({new_line, new_col});
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("miting.in");
    fisierIN >> p >> n >> m >> cuv;
    
    // (time) complexity: O(2 * n * m).
    if (p == 1)
    {
        for (US i = 1; i <= n; ++i)
        {
            char line[60];
            fisierIN >> line;
            for (US j = 0; j < m; ++j)
            {
                A[i][j + 1] = isalpha(line[j]) ? 1 : 0;
            }
        }

        std::pair<US, US> left_most_pos = {0, 0}, right_most_pos = {0, 0};
        // going column-by-column, instead of line-by-line
        for (US j = 1; j <= m; ++j)
        {
            for (US i = 1; i <= n; ++i)
            {
                if (A[i][j])           
                {
                    if (!left_most_pos.first)
                    {
                        left_most_pos = {i, j};
                    }
                    right_most_pos = {i, j};

                }
            }
        }
        std::pair<US, US> top_most_pos = {0, 0}, bot_most_pos = {0, 0};
        // going line-by-line
        for (US i = 1; i <= n; ++i)
        {
            for (US j = 1; j <= m; ++j)
            {
                if (A[i][j])
                {
                    if (!top_most_pos.first)
                    {
                        top_most_pos = {i, j};
                    }
                    bot_most_pos = {i, j};
                }
            }
        }

        US length = right_most_pos.second - left_most_pos.second + 1;
        US width = bot_most_pos.first - top_most_pos.first + 1;
        std::ofstream fisierOUT("miting.out");
        fisierOUT << length * width;
    }
    else
    {
        border();
        
        for (US i = 1; i <= n; ++i)
        {
            char line[60];
            fisierIN >> line;
            for (US j = 0; j < m; ++j)
            {
                if (line[j] == '#')
                {
                    A[i][j + 1] = -1;
                }
                else if (isalpha(line[j]))
                {
                    A[i][j + 1] = 1;
                    Q.push({i, j + 1});
                }
            }
        }
        std::cout << "b4 lee:\n";
        display(A);
        
        Lee();

        std::cout << "after lee:\n";
        display(A);
        
        std::ofstream fisierOUT("miting.out");
    }

}