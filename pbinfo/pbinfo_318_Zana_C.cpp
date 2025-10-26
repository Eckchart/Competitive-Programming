#include <fstream>
#include <utility>
#include <queue>
typedef short S;
typedef unsigned U;
typedef long L;
const U nr_dirs = 4;
const S dl[] = {-1, 0, 1, 0},
        dc[] = {0, 1, 0, -1};
U n, m, k;
L nr_gifts[181][181];
bool A[181][181];
U max_nr_rooms = 0, cur_nr_rooms = 1;
L max_nr_gifts = -1;
std::queue<std::pair<U, U>> Q;


inline bool is_surrounded_by_gifts(U& i, U& j)
{
    return nr_gifts[i - 1][j] != 0 || nr_gifts[i][j + 1] != 0 ||
           nr_gifts[i + 1][j] != 0 || nr_gifts[i][j - 1] != 0;
}


inline bool is_in_matrix(U& i, U& j)
{
    return i >= 1 && i <= n && j >= 1 && j <= m;
}


void Lee()
{
    while (!Q.empty())
    {
        std::pair<U, U> pos = Q.front();
        Q.pop();
        
        for (U i = 0; i < nr_dirs; ++i)
        {
            U new_line = pos.first + dl[i];
            U new_col = pos.second + dc[i];

            if (is_in_matrix(new_line, new_col) && A[new_line][new_col] == 0)
            {
                if (nr_gifts[new_line][new_col] >= max_nr_gifts
                    || (max_nr_gifts == -1 && nr_gifts[new_line][new_col] != 0))
                {
                    ++max_nr_rooms;
                    if (max_nr_gifts == -1 || nr_gifts[new_line][new_col] > max_nr_gifts)
                    {
                        max_nr_gifts = nr_gifts[new_line][new_col];
                        max_nr_rooms = 0;
                    }
                }
                if (nr_gifts[new_line][new_col] == 0)
                {
                    Q.push({new_line, new_col});
                }
                A[new_line][new_col] = 1;
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("zana.in");
    fisierIN >> n >> m >> k;
    for (U i = 0, x, y; i < k; ++i)
    {
        fisierIN >> x >> y;
        ++nr_gifts[n - x + 1][y];
    }

    Q.push({n, 1});
    Lee();

    std::ofstream fisierOUT("zana.out");
    fisierOUT << max_nr_gifts << "\n" << ++max_nr_rooms;
}


// ID: #957.