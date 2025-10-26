#include <fstream>
#include <queue>
#include <utility>
#include <stack>
typedef short S;
typedef unsigned short US;
typedef long L;
typedef unsigned long UL;
const US nr_dirs = 6;
S dx[6] = {-1, 0, 1, 0},
  dy[6] = {0, 1, 0, -1};
// we're also having opposite directions for the vectors,
// although the directions are opposite only for the last 2
// special moves (we don't need the first 4 to be opposite or
// anything).
S opposite_dx[6] = {-1, 0, 1, 0},
  opposite_dy[6] = {0, 1, 0, -1};
US N, M;  // 1 <= N, M <= 1.000;
US index = 4;
UL end_val, len_route = 1;
L A[1002][1002];
std::pair<US, US> end_pos;
std::queue<std::pair<US, US>> Q;
std::stack<std::pair<US, US>> route;


inline bool is_in_matrix(S &i, S &j)
{
    return i >= 1 && i <= N && j >= 1 && j <= M;
}


void add_special_moves(US nr1, char dir1, US nr2, char dir2)
{
    switch (dir1)
    {
    case 'N':
        opposite_dx[index] = nr1;
        dx[index] = -nr1;
        break;
    default:  // i.e. dir1 is 'S'.
        opposite_dx[index] = -nr1;
        dx[index] = nr1;
    }

    switch (dir2)
    {
    case 'V':
        opposite_dy[index] = nr2;
        dy[index] = -nr2;
        break;
    default:  // i.e. dir2 is 'E'.
        opposite_dy[index] = -nr2;
        dy[index] = nr2;
    }
    ++index;
}


inline void empty_queue()
{
    while (!Q.empty())
    {
        Q.pop();
    }
}


void Lee()
{
    while (true)
    {
        const std::pair<const US, const US> pos = Q.front();
        Q.pop();

        for (US i = 0; i < nr_dirs; ++i)
        {
            S new_line = pos.first + dx[i];
            S new_col = pos.second + dy[i];

            if (is_in_matrix(new_line, new_col) && A[new_line][new_col] == 0)
            {
                A[new_line][new_col] = A[pos.first][pos.second] + 1;
                if (new_line == N)
                {
                    end_pos = {new_line, new_col};
                    end_val = A[new_line][new_col];
                    empty_queue();
                    return;
                }
                Q.push({new_line, new_col});
            }
        }
    }
}


void Retrace()
{
    std::pair<US, US> good_coords;
    Q.push(end_pos);
    route.push(end_pos);

    while (true)
    {
        const std::pair<const US, const US> pos = Q.front();
        Q.pop();

        for (US i = 0; i < nr_dirs; ++i)
        {
            S new_line = pos.first + opposite_dx[i];
            S new_col = pos.second + opposite_dy[i];

            // it is very important to check that the position (new_line, new_col) be
            // in the matrix *FIRSTLY*, and then access that position's value to check
            // for stuff (I THINK). 
            if (is_in_matrix(new_line, new_col) && A[new_line][new_col] == end_val - 1)
            {
                good_coords = {new_line, new_col};
            }
            // for second condition, we're comparing A[new_line][new_col]
            // with 1 because, upon finding a free position on the first
            // line, we change its value to 1 (in the main() function).
            // and yes, stuff goes wrong if we use an else if (for this).
            if (new_line == 1 && A[new_line][new_col] == 1)
            {
                route.push({1, new_col});
                ++len_route;
                return;
            }
        }
        Q.push(good_coords);
        route.push(good_coords);
        ++len_route;
        --end_val;
    }
}


int main()
{
    std::ifstream fisierIN("brutar.in");
    fisierIN >> N >> M;
    for (US i = 1; i <= N; ++i)
    {
        char line[1000];
        fisierIN >> line;
        for (US j = 0; j < M; ++j)
        {
            if (line[j] == 'X')
            {
                A[i][j + 1] = -1;
            }
        }
    }

    US nr1, nr2;
    // dir -> direction
    char dir1, dir2;
    fisierIN >> nr1 >> dir1 >> nr2 >> dir2;
    add_special_moves(nr1, dir1, nr2, dir2);
    fisierIN >> nr1 >> dir1 >> nr2 >> dir2;
    add_special_moves(nr1, dir1, nr2, dir2);

    for (US j = 1; j <= M; ++j)
    {
        if (A[1][j] == 0)
        {
            A[1][j] = 1;
            Q.push({1, j});
        }
    }
    
    Lee();
    Retrace();

    std::ofstream fisierOUT("brutar.out");
    fisierOUT << len_route << "\n";
    while (!route.empty())
    {
        fisierOUT << route.top().first << " " << route.top().second << "\n";
        route.pop();
    }
}


// HAHAHAHHAHAHAHAAHHAHAHAHA.


// ID: #1761.