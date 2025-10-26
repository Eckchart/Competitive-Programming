#include <fstream>
#include <utility>
#include <stack>
#include <vector>
#include <queue>
using S = short;
using US = unsigned short;
using L = long;
using UL = unsigned long;
const US nr_dirs = 2;
//               S  E
const US dl[] = {1, 0},
         dc[] = {0, 1};
//                  N  W
const S op_dl[] = {-1, 0},
        op_dc[] = {0, -1};
US N, nr_commands;
std::vector<US> commands;
std::stack<std::pair<US, US>> route;
L A[101][101], init[101][101];
bool C[101][101];


struct Pos
{
    // doing it like this instead of having all be 'US' in order to
    // avoid shit like Q1.push({(US)new_line, (US)new_col, US(Q1_pos.index + 1)})...
    S x, y;
    int index;
};
std::queue<Pos> Q1, Q2;


inline bool is_in_matrix(S x, S y)
{
    return x >= 1 && x <= N && y >= 1 && y <= N;
}


UL Lee(const Pos &elem)
{
    Q1.push(elem);
    C[elem.x][elem.y] = 1;
    
    while (!Q1.empty() && Q1.front().index < nr_commands)
    {
        // making this a reference messes up stuff, since
        // you're referencing Q1.front(), and then deleting
        // it, so who knows what happens to its (its = Q1.front)
        // former memory location (I guess it's UB?).
        const Pos Q1_pos = Q1.front();
        Q1.pop();

        for (US i = 0; i < nr_dirs; ++i)
        {
            S new_line = Q1_pos.x + commands[Q1_pos.index] * dl[i];
            S new_col = Q1_pos.y + commands[Q1_pos.index] * dc[i];

            if (is_in_matrix(new_line, new_col))  // if is in matrix
            {
                if (C[new_line][new_col] == 0)  // if it hasn't been visited before
                {
                    A[new_line][new_col] += A[Q1_pos.x][Q1_pos.y];
                    C[new_line][new_col] = 1;
                    Q1.push({new_line, new_col, Q1_pos.index + 1});
                }
                // search for highest possible value
                else if (A[Q1_pos.x][Q1_pos.y] + init[new_line][new_col] > A[new_line][new_col])
                {
                    A[new_line][new_col] = A[Q1_pos.x][Q1_pos.y] + init[new_line][new_col];
                    // doesn't work with emplace ??,,
                    // do something about these fuckin 'US'es ??
                    Q1.push({new_line, new_col, Q1_pos.index + 1});
                }
            }
        }
    }

    return A[N][N];
}


void Retrace(const Pos &elem)
{
    Q2.push(elem);
    route.push({elem.x, elem.y});

    while (route.top().first != 1 || route.top().second != 1)
    {
        std::pair<S, S> best_pos;
        // making this a reference messes up stuff, since
        // you're referencing Q1.front(), and then deleting
        // it, so who knows what happens to its (its = Q1.front)
        // former memory location (I guess it's UB?).
        const Pos Q2_pos = Q2.front();
        Q2.pop();

        for (US i = 0; i < nr_dirs; ++i)
        {
            S new_line = Q2_pos.x + commands[Q2_pos.index] * op_dl[i];
            S new_col = Q2_pos.y + commands[Q2_pos.index] * op_dc[i];

            if (is_in_matrix(new_line, new_col) &&
                A[Q2_pos.x][Q2_pos.y] - init[Q2_pos.x][Q2_pos.y] == A[new_line][new_col])
            {
                best_pos = {new_line, new_col};
            }
        }
        route.push(best_pos);
        Q2.push({best_pos.first, best_pos.second, Q2_pos.index - 1});
    }
}


int main()
{
    std::ifstream fisierIN("sudest.in");
    fisierIN >> N;
    for (US i = 1; i <= N; ++i)
    {
        for (US j = 1; j <= N; ++j)
        {
            fisierIN >> A[i][j];
            init[i][j] = A[i][j];
        }
    }
    fisierIN >> nr_commands;
    for (US i = 0, nr; i < nr_commands; ++i)
    {
        fisierIN >> nr;
        commands.push_back(nr);  
    }

    std::ofstream fisierOUT("sudest.out");
    fisierOUT << Lee({1, 1, 0}) << "\n";
    fisierOUT.close();

    Retrace({(S)N, (S)N, nr_commands - 1});

    fisierOUT.open("sudest.out", std::ios::app);  // open in "append" mode
    while (!route.empty())
    {
        fisierOUT << route.top().first << " " << route.top().second << "\n";
        route.pop();
    }
}


// I guess it's easier to do the retracing from (N, N) to (1, 1),
// rather than (1, 1) to (N, N)...


// ID: #1538.