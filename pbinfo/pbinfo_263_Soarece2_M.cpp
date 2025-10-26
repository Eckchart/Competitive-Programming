#include <fstream>
#include <queue>
#include <utility>
#include <stack>
typedef unsigned short US;
const US nr_dirs = 4;
const short dx[] = {-1, 0, 1, 0},
            dy[] = {0, 1, 0, -1};
// the characters are in this order because we need
// their counterpart (i.e. it would normally be
// {'N', 'E', 'S', 'V'}, and the counterparts
// would just be what we've written).
const char coords[] = {'S', 'V', 'N', 'E'};
US n, m;  // 1 <= n, m <= 1.000
unsigned long len_route = 0;
std::stack<char> route;
long A[1002][1002];
std::queue<std::pair<US, US>> Q;


struct Position
{
    US lin, col;
} mouse, cheese;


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
    // the condition is '!Q.empty()' and not 'true' because
    // we can encounter a situation where we cannot get to
    // the (position of the) cheese, in which case the loop
    // would run forever if the condition were just 'true'.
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
            else if (new_line == cheese.lin && new_col == cheese.col)
            {
                A[new_line][new_col] = A[pos.first][pos.second] + 1;
                // emptying queue (we need it empty)
                while (!Q.empty())
                {
                    Q.pop();
                }
                // Return nothing, and simply exit out of the function.
                return;
            }
        }
    }
    return;
}


void Retrace()
{
    unsigned long last = 0;
    US direction;
    std::pair<US, US> best_coords;

    while (true)
    {
        std::pair<US, US> pos = Q.front();
        Q.pop();

        for (US i = 0; i < nr_dirs; ++i)
        {
            US new_line = pos.first + dx[i];
            US new_col = pos.second + dy[i];

            if (A[new_line][new_col] > 0 &&
               (A[new_line][new_col] < last || last == 0))
            {
                last = A[new_line][new_col];
                best_coords = {new_line, new_col};
                direction = i;
            }
            else if (new_line == mouse.lin && new_col == mouse.col)
            {
                route.push(coords[i]);
                ++len_route;
                return;
            }
        }
        Q.push(best_coords);
        route.push(coords[direction]);
        ++len_route;
    }
}


int main()
{
    std::ifstream fisierIN("soarece2.in");
    fisierIN >> n >> m;
    border();
    for (US i = 1; i <= n; ++i)
    {
        char cur_line[1000];
        fisierIN >> cur_line;
        for (US j = 0; j < m; ++j)
        {
            if (cur_line[j] == '#')
            {
                A[i][j + 1] = -1;
            }
            else if (cur_line[j] == 'S')
            {
                mouse.lin = i;
                mouse.col = j + 1;
                Q.push({i, j + 1});
            }
            else if (cur_line[j] == 'B')
            {
                cheese.lin = i;
                cheese.col = j + 1;
            }
        }
    }
    
    Lee();
    std::ofstream fisierOUT("soarece2.out");
    if (A[cheese.lin][cheese.col] == 0)
    {
        fisierOUT << 0;
    }
    else
    {
        Q.push({cheese.lin, cheese.col});
        Retrace();
        fisierOUT << len_route << "\n";
        while (!route.empty())
        {
            fisierOUT << route.top();
            route.pop();
        }
    }
}


// ID: #880.