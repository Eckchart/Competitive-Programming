#include <cstdio>
#include <queue>
using namespace std;
using ULL = unsigned long long;
using LL = long long;
using pii = pair<int, int>;
const int dl[] = {-1, 0, 1, 0},
          dc[] = {0, 1, 0, -1};
char A[182][183];
int n, m;
queue<pii> pixels;
int res[182][182];


inline bool is_in_bitmap(const int &i, const int &j)
{
    return i >= 0 && i < n && j >= 0 && j < m;
}


void bfs()
{
    while (!pixels.empty())
    {
        const pii pixel = pixels.front();
        pixels.pop();

        for (int i = 0; i < 4; ++i)
        {
            int new_line = pixel.first + dl[i];
            int new_col = pixel.second + dc[i];

            if (is_in_bitmap(new_line, new_col) && res[new_line][new_col] == 0)
            {
                res[new_line][new_col] = res[pixel.first][pixel.second] + 1;
                pixels.push({new_line, new_col});
            }
        }
    }
}


int main()
{
    int t;
    scanf("%i", &t);

    while (t--)
    {
        scanf("%i%i", &n, &m);
        for (int i = 0; i < n; ++i)
        {
            scanf("%s", A[i]);
        }

        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < m; ++j)
            {
                if (A[i][j] == '1')
                {
                    pixels.push({i, j});
                    res[i][j] = 1;
                }
            }
        }

        bfs();

        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < m; ++j)
            {
                printf("%i ", res[i][j] - 1);
                res[i][j] = 0;
            }
            printf("\n");
        }
    }
}
