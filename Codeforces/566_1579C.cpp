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


int main()
{
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cin.tie(0)->sync_with_stdio(0);

    int t;
    cin >> t;
    while (t--)
    {
        int n, m, k;
        cin >> n >> m >> k;
        vector<string> field(n, string(m, '?'));
        for (int i = 0; i < n; ++i)
        {
            cin >> field[i];
        }
        vector<vector<bool>> marked(n, vector<bool>(m));
        for (int tick_size = k; tick_size <= min(n, m); ++tick_size)
        {
            for (int i = 0; i < n; ++i)
            {
                for (int j = 0; j < m; ++j)
                {
                    if (field[i][j] == '*')
                    {
                        bool is_good{true};
                        int q = i, r = j, nr_found{};
                        for (int z = 0; z < tick_size && q < n && r < m && is_good; ++z, ++q, ++r)
                        {
                            nr_found += field[q][r] == '*';
                            is_good &= field[q][r] == '*';
                            if (r + 2 * tick_size - 2 * z < m)
                            {
                                nr_found += field[q][r + 2 * tick_size - 2 * z] == '*';
                                is_good &= field[q][r + 2 * tick_size - 2 * z] == '*';
                            }
                            else
                            {
                                is_good = false;
                            }
                        }
                        if (q < n && r < m)
                        {
                            is_good &= field[q][r] == '*';
                        }
                        else
                        {
                            is_good = false;
                        }
                        if (is_good)
                        {
                            tie(q, r) = tie(i, j);
                            for (int z = 0; z < tick_size && q < n && r < m; ++z, ++q, ++r)
                            {
                                marked[q][r] = true;
                                if (r + 2 * tick_size - 2 * z < m)
                                {
                                    marked[q][r + 2 * tick_size - 2 * z] = true;
                                }
                            }
                                /* assert(q < n && r < m); */
                            marked[q][r] = true;
                        }
                    }
                }
            }
        }
        bool can_obt{true};
        for (int i = 0; i < n && can_obt; ++i)
        {
            for (int j = 0; j < m && can_obt; ++j)
            {
                if (field[i][j] == '.')
                {
                        /* assert(!marked[i][j]); */
                    continue;
                }
                can_obt &= marked[i][j];
            }
        }
        cout << (can_obt ? "YES\n" : "NO\n");
    }
}
