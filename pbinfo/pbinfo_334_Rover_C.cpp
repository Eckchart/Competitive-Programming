#include <fstream>
#include <algorithm>
#include <deque>
#include <cstring>
using namespace std;
using S = short;
using US = unsigned short;
using L = long;
using UL = unsigned long;
const US nr_dirs = 4;
             //  N  E  S  W  
const S dl[] = {-1, 0, 1, 0},
        dc[] = {0, 1, 0, -1};
US V, N, G;
UL nr_dangerous;
deque<pair<US, US>> elems, Q;
// dp[i][j] signifies the (minimum) number of dangerous zones
// we need to go through to get to (i, j).
L init_mat[502][502], dp[502][502];
bool is_vis[502][502];


inline void reset()
{
    for (US i = 1; i <= N; ++i)
    {
        memset(is_vis[i], 0, sizeof is_vis[i]);
    }
}


inline bool is_in_matrix(const US &i, const US &j)
{
    return i >= 1 && i <= N && j >= 1 && j <= N;
}


inline bool is_dangerous(const US &i, const US &j, const US &G)
{
    return init_mat[i][j] < G;
}


void Lee(const US &x, const US &y)
{
    memset(dp, -1, sizeof dp);
    dp[x][y] = 0;

    elems.push_front({x, y});
    while (!elems.empty())
    {
        const pair<US, US> pos = elems.front();
        elems.pop_front();

        for (US i = 0; i < nr_dirs; ++i)
        {
            US new_line = pos.first + dl[i];
            US new_col = pos.second + dc[i];

            // !!!
            if (is_in_matrix(new_line, new_col) && dp[new_line][new_col] == -1)
            {
                if (!is_dangerous(new_line, new_col, G))
                {
                    dp[new_line][new_col] = dp[pos.first][pos.second];
                    elems.push_front({new_line, new_col});
                }
                else
                {
                    dp[new_line][new_col] = dp[pos.first][pos.second] + 1;
                    elems.push_back({new_line, new_col});
                }
            }
        }
    }
}


void Lee2(US x, US y, US G)
{
    Q.push_front({x, y});

    while (!Q.empty())
    {
        const pair<US, US> pos = Q.front();
        is_vis[pos.first][pos.second] = 1;
        Q.pop_front();

        for (US i = 0; i < nr_dirs; ++i)
        {
            US new_line = pos.first + dl[i];
            US new_col = pos.second + dc[i];

            if (init_mat[new_line][new_col] >= 1 && !is_dangerous(new_line, new_col, G) &&
                is_vis[new_line][new_col] == 0)
            {
                Q.push_front({new_line, new_col});
            }
        }
    }
}


int main()
{
    ifstream cin("rover.in");
    cin >> V >> N;

    if (V == 1)
    {
        cin >> G;

        for (US i = 1; i <= N; ++i)
        {
            for (US j = 1; j <= N; ++j)
            {
                cin >> init_mat[i][j];
            }
        }

        Lee(1, 1);

        ofstream cout("rover.out");
        cout << dp[N][N];
    }
    else
    {
        L max_stability = 0;
        for (US i = 1; i <= N; ++i)
        {
            for (US j = 1; j <= N; ++j)
            {
                cin >> init_mat[i][j];
                max_stability = max(max_stability, init_mat[i][j]);
            }
        }

        US res_G;
        US left = 1, right = max_stability, mid;
        while (left <= right) 
        {
            mid = (left + right) / 2;
            Lee2(1, 1, mid);

            // G is too big, make smaller.
            if (is_vis[N][N] == 0)
            {
                right = mid - 1;
            }
            // G is good, (but) *try* bigger (in order
            // to get a maximum possible value).
            else
            {
                res_G = mid;
                left = mid + 1;
            }
            reset();
        }

        ofstream cout("rover.out");

        cout << res_G;
    }
}


// Note: If you don't use deque, then for the last test of the
// first task (only first task needs deque), you get a TLE,
// because verifying dangerous and non-dangerous zones alike
// isn't the same as firstly (and as fast as possible) verifying
// non-dangerous positions, i.e. firstly getting to (N, N) as close
// as possible, as fast as possible, and *then* seeing how many
// dangerous zones you need to go through to get to (N, N), or
// something like that (I also think it'd just be plain wrong!!).


// ID: #1998.
