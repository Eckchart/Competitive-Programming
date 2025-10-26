#include <fstream>
#include <algorithm>
#include <utility>
#include <ios>
using S = short;
using US = unsigned short;
using L = long;
const US nr_dirs = 4;
            //  W  S  E   N
const S dl[] = {0, 1, 0, -1},
        dc[] = {-1, 0, 1, 0};
US C, N;
US nr_rooms, cur_area, max_area;
L H[102][102];
bool vis[102][102];
std::pair<US, US> cur_top_left, cur_bot_right;
std::pair<US, US> res_top_left, res_bot_right;


void border()
{
    for (US i = 0; i <= N + 1; ++i)
    {
        H[0][i] = H[i][0] = H[N + 1][i] = H[i][N + 1] = -1;
    }
}


inline bool is_wall(const US &nr, const US &bit)
{
    return nr & (1 << bit);
}


void Fill(const US &x, const US &y)
{
    if (vis[x][y] == 0)
    {
        ++cur_area;
    }
    vis[x][y] = 1;

    for (US i = 0; i < nr_dirs; ++i)
    {
        US new_line = x + dl[i];
        US new_col = y + dc[i];

        if (H[new_line][new_col] != -1 && vis[new_line][new_col] != 1 &&
            !is_wall(H[x][y], i))
        {
            Fill(new_line, new_col);
        }
        if (is_wall(H[x][y], 1) && is_wall(H[x][y], 2))
        {
            cur_bot_right = {x, y};
        }
    }
}


int main()
{
    std::ios_base::sync_with_stdio(false);
    std::ifstream fisierIN("castel1.in");
    fisierIN.tie(NULL);

    fisierIN >> C >> N;
    border();  
    for (US i = 1; i <= N; ++i)
    {
        for (US j = 1; j <= N; ++j)
        {
            fisierIN >> H[i][j];
        }
    }

    for (US i = 1; i <= N; ++i)
    {
        for (US j = 1; j <= N; ++j)
        {
            if (is_wall(H[i][j], 0) && is_wall(H[i][j], 3) && vis[i][j] != 1)
            {
                cur_top_left = {i, j};
                Fill(i, j);

                if (cur_area > max_area)
                {
                    max_area = cur_area;
                    res_top_left = cur_top_left;
                    res_bot_right = cur_bot_right;
                }

                cur_area = 0;
                ++nr_rooms;
            }
        }
    }

    std::ofstream fisierOUT("castel1.out");
    fisierOUT.tie(NULL);
    switch (C)
    {
    case 1:
        fisierOUT << nr_rooms;
        break;
    case 2:
        fisierOUT << max_area;
        break;

    default:
        fisierOUT << res_top_left.first << " " << res_top_left.second << " " <<
                     res_bot_right.first << " " << res_bot_right.second;
    }
}


// ID: #2436.