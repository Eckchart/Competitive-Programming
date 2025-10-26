#include <fstream>
#include <algorithm>
#include <utility>
#include <queue>
using S = short;
using US = unsigned short;
US nr_dirs = 4;
             //  N  E  S  W
const S dl[] = {-1, 0, 1, 0},
        dc[] = {0, 1, 0, -1};
                                            //  N       E       S        W
const std::pair<const S, const S> dirs[] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
US N, X, Y, L;
// a_len -> required length (number) for solving a).
US line, col, a_len, res;
S A[52][52];
long B[102][102];
std::pair<US, US> passed_point, cur_point;
std::queue<std::pair<const US, const US>> Q;


void Lee()
{
    while (!Q.empty())
    {
        const std::pair<const S, const S> dir = Q.front();
        Q.pop();

        if (A[line][col] == 0)
        {
            A[line][col] = A[line - dir.first][col - dir.second] + 1;
            
            if (a_len)
            {
                ++a_len;
            }
        }
        if (line == passed_point.first && col == passed_point.second)
        {
            ++a_len;
        }
        line += dir.first;
        col += dir.second;
    }
}


inline bool is_in_matrix(S& i, S& j)
{
    return i >= 0 && i <= 2 * N + 2 && j >= 0 && j <= 2 * N + 2;
}


inline bool is_in_matrix2(S i, S j)
{
    return i >= 1 && i <= 2 * N && j >= 1 && j <= 2 * N;
}


void Fill(US x, US y)
{
    for (US i = 0; i < nr_dirs; ++i)
    {
        S new_line = x + dl[i];
        S new_col = y + dc[i];

        if (is_in_matrix(new_line, new_col) && B[new_line][new_col] == 0)
        {
            B[new_line][new_col] = 2;
            Fill(new_line, new_col);
        }
    }
}


int main()
{
    std::ifstream fisierIN("zona2.in");
    fisierIN >> X >> Y >> N >> L;

    A[X][Y] = 1;
    line = X, col = Y;     // for a)
    passed_point = {X, Y}; // for a)

    B[2 * X][2 * Y] = 1;
    cur_point = {2 * X, 2 * Y};

    for (US i = 0, dir; i < L; ++i)
    {
        fisierIN >> dir;
        // decrement (by one) because our indexing begins from 0.
        --dir;

        passed_point.first += dirs[dir].first,
            passed_point.second += dirs[dir].second;

        B[cur_point.first][cur_point.second] = 1;
        B[cur_point.first + dirs[dir].first][cur_point.second + dirs[dir].second] = 1;
        cur_point.first += 2 * dirs[dir].first;
        cur_point.second += 2 * dirs[dir].second;

        Q.push(dirs[dir]);
    }

    // a)
    Lee();

    // b)
    Fill(0, 0);

    for (S i = 1; i <= N; ++i)
    {
        for (S j = 1; j <= N; ++j)
        {
            if (is_in_matrix2((2 * i) - 1, (2 * j) - 1) && B[(2 * i) - 1][(2 * j) - 1] == 0)
            {
                ++res;
            }
        }
    }

    std::ofstream fisierOUT("zona2.out");
    fisierOUT << a_len << "\n" << res;
}


// ID: #1038.
