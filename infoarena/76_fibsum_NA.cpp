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
#define ar array
const int M = 1e9 + 7;


int main()
{
    ifstream cin("fibsum.in");
    ofstream cout("fibsum.out");

    auto matrix_mult = [](const ar<ar<ll, 3>, 3> &mat1, const ar<ar<ll, 3>, 3> &mat2) -> ar<ar<ll, 3>, 3>
    {
        const int res_nr_lines = mat1.size(), res_nr_cols = mat2.front().size(), nr_cols_mat1 = mat1.front().size();
        ar<ar<ll, 3>, 3> res_mat;
        res_mat.fill({0, 0, 0});
        for (int i = 0; i < res_nr_lines; ++i)
        {
            for (int j = 0; j < res_nr_cols; ++j)
            {
                for (int k = 0; k < nr_cols_mat1; ++k)
                {
                    res_mat[i][j] = (res_mat[i][j] + mat1[i][k] * mat2[k][j]) % M;
                }
            }
        }
        return res_mat;
    };

    auto fast_exp = [&matrix_mult](ar<ar<ll, 3>, 3> base, int exp) -> ar<ar<ll, 3>, 3>
    {
        ar<ar<ll, 3>, 3> res;
        res.fill({0, 0, 0});
        res[0][0] = res[1][1] = 1;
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

    auto solve = [&](const int n) -> ll
    {
        ar<ar<ll, 3>, 3> trans_mat{{{1, 1},
                                    {1, 0}}};
        ar<ar<ll, 3>, 3> base_mat{{{1},
                                   {1}}};
        trans_mat = fast_exp(trans_mat, n - 1);
        return matrix_mult(trans_mat, base_mat).front().front();
    };

    int T;
    cin >> T;

    while (T--)
    {
        int left, right;
        cin >> left >> right;

        cout << (solve(right + 2) - solve(left - 1 + 2) + M) % M << "\n";
    }
}
