#include <iostream>
#include <bitset>
using namespace std;
short t, n, m;
const short dl[] = {-1, 0, 1, 0},
            dc[] = {0, 1, 0, -1};
// Pretty important I'd say: the bitset's '101' size (between the angled brackets)
// is the *last* size/dimension of an array.
bitset<101> is_visited[51][51];
short cur_nr_good;
bool can_exit;


inline bool is_in_matrix(const short &i, const short &j)
{
    return i >= 1 && i <= n && j >= 1 && j <= m;
}


void dfs(const short &x, const short &y, const char A[][52])
{
    is_visited[x][y][t] = 1;

    for (short i = 0; i < 4; ++i)
    {
        short new_x = x + dl[i];
        short new_y = y + dc[i];

        if (is_in_matrix(new_x, new_y) && A[new_x][new_y] != '#' && !is_visited[new_x][new_y][t])
        {
            if (A[new_x][new_y] == 'G')
            {
                ++cur_nr_good;
            }
            dfs(new_x, new_y, A);
        }
    }
}


int main()
{
    cin.sync_with_stdio(0);

    cin >> t;

    while (t--)
    {
        cin >> n >> m;

        char A[52][52];
        short nr_good = 0;
        for (short i = 1; i <= n; ++i)
        {
            cin >> (A[i] + 1);

            for (short j = 1; j <= m; ++j)
            {
                if (A[i][j] == 'G')
                {
                    ++nr_good;
                }
            }
        }

        for (short i = 1; i <= n; ++i)
        {
            for (short j = 1; j <= m; ++j)
            {
                if (A[i][j] == 'B')
                {
                    for (short q = 0; q < 4; ++q)
                    {
                        short new_x = i + dl[q];
                        short new_y = j + dc[q];

                        if (is_in_matrix(new_x, new_y) && A[new_x][new_y] != 'B')
                        {
                            A[new_x][new_y] = '#';
                        }
                    }
                }
            }
        }

        // Edge case, since if you have something like
        /* 2 2
         * #B
         * G.
         * the dfs approach of going from (n, m) to every G will return 'yes' (erroneously)
         * as the final answer, even though it isn't so, since we blocked the
         * (n, m) cell, and so the G wouldn't be able to pass it, even if the B
         * is blocked. Not hard to see that when there are only B's (with at least one B
         * adjacent to cell (n, m)), 'yes' should be returned (since all the B's are blocked).
         */
        if (A[n][m] == '#')
        {
            cout << (nr_good ? "No\n" : "Yes\n");
            cur_nr_good = 0;
            continue;
        }

        dfs(n, m, A);

        cout << (cur_nr_good == nr_good ? "Yes\n" : "No\n");

        cur_nr_good = 0;
    }
}
