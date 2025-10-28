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


vector<string> ROTATE_CLOCKWISE(const vector<string> &MAT)
{
    const int nr_lines = MAT.size(), nr_columns = MAT.front().size();
    vector<string> ROTATED_MAT(nr_columns, string(nr_lines, '?'));
    for (int res_line = 0; res_line < nr_columns; ++res_line)
    {
        for (int res_col = 0; res_col < nr_lines; ++res_col)
        {
            ROTATED_MAT[res_line][res_col] = MAT[nr_lines - 1 - res_col][res_line];
        }
    }
    return ROTATED_MAT;
}


int main()
{
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cin.tie(0)->sync_with_stdio(0);

    int N;
    cin >> N;
    vector<string> S(N, string(N, '?')), T(N, string(N, '?'));
    for (int k = 0; k < 2; ++k)
    {
        swap(S, T);
        for (int i = 0; i < N; ++i)
        {
            cin >> T[i];
        }
    }
    for (int i = 0; i < 4; ++i, S = ROTATE_CLOCKWISE(S))
    {
        // Get dx, dy.
        pi first_octothorpe_S{-1, -1};
        for (int j = 0; j < N && first_octothorpe_S == make_pair(-1, -1); ++j)
        {
            for (int k = 0; k < N && first_octothorpe_S == make_pair(-1, -1); ++k)
            {
                if (S[j][k] == '#')
                {
                    first_octothorpe_S = {j, k};
                }
            }
        }
        int dx(2e9), dy(2e9);
        for (int j = 0; j < N && dx == 2e9; ++j)
        {
            for (int k = 0; k < N && dx == 2e9; ++k)
            {
                if (T[j][k] == '#')
                {
                    dx = k - first_octothorpe_S.second;
                    dy = j - first_octothorpe_S.first;
                }
            }
        }
        vector<string> new_S(N, string(N, '.'));
        bool is_bad{false};
        for (int j = 0; j < N && !is_bad; ++j)
        {
            for (int k = 0; k < N && !is_bad; ++k)
            {
                if (k + dx >= 0 && k + dx < N && j + dy >= 0 && j + dy < N)
                {
                    new_S[j + dy][k + dx] = S[j][k];
                }
                else if (S[j][k] == '#')
                {
                    is_bad = true;
                }
            }
        }
        if (is_bad)
        {
            continue;
        }
        if (new_S == T)
        {
            cout << "Yes";
            return 0;
        }
    }
    cout << "No";
}
