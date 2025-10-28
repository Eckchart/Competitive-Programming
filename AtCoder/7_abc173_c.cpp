#include <iostream>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
char A[6][7];
int nr_black_line[6], nr_black_col[6];
int H, W, K, res, tot_nr_black;


int main()
{
    cin.sync_with_stdio(0);

    cin >> H >> W >> K;

    for (int i = 0; i < H; ++i)
    {
        cin >> A[i];
        for (int j = 0; j < W; ++j)
        {
            nr_black_line[i] += A[i][j] == '#';
            nr_black_col[j] += A[i][j] == '#';
            tot_nr_black += A[i][j] == '#';
        }
    }

    vector<int> lines;
    int res = 0;
    for (int lines_subset = 0; lines_subset < (1 << H); ++lines_subset)
    {
        for (int cols_subset = 0; cols_subset < (1 << W); ++cols_subset)
        {
            int nr_del = 0;
            for (int i = 0; i < H; ++i)
            {
                if ((1 << i) & lines_subset)
                {
                    nr_del += nr_black_line[i];
                    lines.emplace_back(i);
                }
            }
            for (int j = 0; j < W; ++j)
            {
                if ((1 << j) & cols_subset)
                {
                    nr_del += nr_black_col[j];
                    for (const int &line : lines)
                    {
                        nr_del -= A[line][j] == '#';
                    }
                }
            }
            
            if (tot_nr_black - nr_del == K)
            {
                ++res;
            }

            lines.clear();
        }
    }

    cout << res;
}
