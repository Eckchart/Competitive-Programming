#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int M = 1e5 + 3;


int main()
{
    ifstream cin("2sah.in");
    ofstream cout("2sah.out");

    int t, n, k;
    cin >> t >> n >> k;

    auto mod = [](const ll a) -> ll
    {
        return a % M;
    };
    
    auto fast_exp = [&](ll a, int b) -> ll
    {
        ll res{1};
        while (b)
        {
            if (b & 1)
            {
                res = mod(res * a);
            }
            a = mod(a * a);
            b >>= 1;
        }
        return res;
    };

    switch (t)
    {
    case 1:
        cout << fast_exp(3, k - 1);

        break;

    default:
    {
        auto matrix_mult = [&](const vector<vector<ll>> &mat1, const vector<vector<ll>> &mat2) -> vector<vector<ll>>
        {
            const int res_nr_lines = mat1.size(), res_nr_cols = mat2.front().size(), nr_lines_mat2 = mat2.size();
            vector<vector<ll>> res_mat(res_nr_lines, vector<ll>(res_nr_cols));
            for (int i = 0; i < res_nr_lines; ++i)
            {
                for (int j = 0; j < res_nr_cols; ++j)
                {
                    for (int k = 0; k < nr_lines_mat2; ++k)
                    {
                        res_mat[i][j] = mod(res_mat[i][j] + mat1[i][k] * mat2[k][j]);
                    }
                }
            }
            return res_mat;
        };

        auto fast_matrix_exp = [&](vector<vector<ll>> base, int exp) -> vector<vector<ll>>
        {
            const int res_nr_cols = base.front().size();
            vector<vector<ll>> res(res_nr_cols, vector<ll>(res_nr_cols));
            // If 'base' is *NOT* a square matrix, I guess we still initialise 'res' as a square matrix, as follows:
            // the nr. of lines of 'res' will be equal to the number of columns of 'base', and (OBVIOUSLY) the nr. of
            // columns of 'res' will then be equal to its number of lines, and thence, I reckon things should work out ;d
            for (int i = 0; i < res_nr_cols; ++i)
            {
                res[i][i] = 1;
            }
            while (exp)
            {
                if (exp & 1)
                {
                    res = matrix_mult(res, base);
                }
                base = matrix_mult(base, base);
                exp /= 2;
            }
            return res;
        };

        // "Transition matrix".
        const vector<vector<ll>> trans_mat{{0, 1, 0},
                                           {0, 0, 1},
                                           {1, 1, 1}};
        // "Base matrix".
        const vector<vector<ll>> base_mat{{1},
                                          {1},
                                          {2}};
        // Tip: Order of operations/multiplications *matters* when multiplying matrices!!!
        cout << matrix_mult(fast_matrix_exp(trans_mat, n + 1 - k), base_mat)[0][0];
    }
    }
}
