#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int a, b, c, d, n;
    cin >> a >> b >> c >> d >> n;

    vector<int> x(n);
    for (auto &nr : x)
    {
        cin >> nr;
    }

    vector<vector<char>> mat(max(b, d), vector<char>(a + c, '.'));
    for (int i = 0; i < b; ++i)
    {
        for (int j = 0; j < a; ++j)
        {
            mat[i][j] = '?';
        }
    }
    for (int i = 0; i < d; ++i)
    {
        for (int j = 0; j < c; ++j)
        {
            mat[i][j + a] = '?';
        }
    }
    
    char cur_chr{'a'};
    int down = a & 1, cur_chr_idx{};
    for (int j = 0; j < a + c; ++j)
    {
        // down
        if (j % 2 == down)
        {
            for (int i = 0; i < max(b, d); ++i)
            {
                if (mat[i][j] == '.')
                {
                    continue;
                }

                mat[i][j] = cur_chr;
                if (--x[cur_chr_idx] == 0)
                {
                    ++cur_chr;
                    ++cur_chr_idx;
                }
            }
        }
        // up
        else
        {
            for (int i = max(b, d) - 1; ~i; --i)
            {
                if (mat[i][j] == '.')
                {
                    continue;
                }
                
                mat[i][j] = cur_chr;
                if (--x[cur_chr_idx] == 0)
                {
                    ++cur_chr;
                    ++cur_chr_idx;
                }
            }
        }
    }

    cout << "YES\n";
    for (const auto &row : mat)
    {
        for (const char chr : row)
        {
            cout << chr;
        }
        cout << "\n";
    }
}
