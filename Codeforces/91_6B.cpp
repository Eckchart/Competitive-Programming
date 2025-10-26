#include <iostream>
using namespace std;
const short dl[] = {-1, 0, 1,  0},
            dc[] = { 0, 1, 0, -1};
char A[101][101];
short n, m;
char pres_chr;
int nr_deputies;
bool is_deputy = false;


inline bool is_in_matrix(const short &i, const short &j)
{
    return i > 0 && i <= n && j > 0 && j <= m;
}


void dfs(const short &x, const short &y, const char chr)
{
    A[x][y] = '1';

    for (short i = 0; i < 4; ++i)
    {
        short new_x = x + dl[i];
        short new_y = y + dc[i];

        if (is_in_matrix(new_x, new_y))
        {
            if (A[new_x][new_y] == pres_chr)
            {
                is_deputy = true;
            }
            else if (A[new_x][new_y] == chr)
            {
                dfs(new_x, new_y, chr);
            }
        }
    }
}


int main()
{
    cin.sync_with_stdio(0);

    cin >> n >> m >> pres_chr;

    for (short i = 1; i <= n; ++i)
    {
        cin >> (A[i] + 1);
    }

    for (short i = 1; i <= n; ++i)
    {
        for (short j = 1; j <= m; ++j)
        {
            if (A[i][j] != '1' && A[i][j] != '.' && A[i][j] != pres_chr)
            {
                dfs(i, j, A[i][j]);

                nr_deputies += is_deputy;

                is_deputy = false;  // Reset.
            }
        }
    }

    cout << nr_deputies;
}