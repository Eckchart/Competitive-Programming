#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("bemo.in");
ofstream cout("bemo.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int R, C;
    cin >> R >> C;
    vector<vector<int>> mat(R, vector<int>(C));
    vector<pi> pos(R * C + 1);
    vector<bool> is_on_opt_path(R * C + 1, true);
    for (int i = 0; i < R; ++i)
    {
        for (int j = 0; j < C; ++j)
        {
            cin >> mat[i][j];
            pos[mat[i][j]] = {i, j};
        }
    }
    for (int nr = 1; nr <= R * C; ++nr)
    {
        if (!is_on_opt_path[nr])
        {
            continue;
        }
        is_on_opt_path[nr] = true;
        for (int i = pos[nr].first - 1; ~i; --i)
        {
            if (pos[nr].second + 1 < C && !is_on_opt_path[mat[i][pos[nr].second + 1]])
            {
                break;
            }
            for (int j = pos[nr].second + 1; j < C; ++j)
            {
                if (!is_on_opt_path[mat[i][j]])
                {
                    break;
                }
                is_on_opt_path[mat[i][j]] = false;
            }
        }
        for (int i = pos[nr].first + 1; i < R; ++i)
        {
            if (pos[nr].second - 1 >= 0 && !is_on_opt_path[mat[i][pos[nr].second - 1]])
            {
                break;
            }
            for (int j = pos[nr].second - 1; ~j; --j)
            {
                if (!is_on_opt_path[mat[i][j]])
                {
                    break;
                }
                is_on_opt_path[mat[i][j]] = false;
            }
        }
    }
    for (int i = 0; i < R; ++i)
    {
        for (int j = 0; j < C; ++j)
        {
            if (is_on_opt_path[mat[i][j]])
            {
                cout << mat[i][j] << " ";
            }
        }
    }
}
