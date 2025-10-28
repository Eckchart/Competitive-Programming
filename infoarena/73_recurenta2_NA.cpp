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
const int M = 666013;


int main()
{
    ifstream cin("recurenta2.in");
    ofstream cout("recurenta2.out");

    ll A, B, C, X1, X2, N;
    cin >> A >> B >> C >> X1 >> X2 >> N;

    auto mod = [](const ll a) -> ll
    {
        return a % M;
    };

    auto matrix_mult = [&](const vector<vector<ll>> &mat1, const vector<vector<ll>> &mat2) -> vector<vector<ll>>
    {
        const int nr_lines1 = mat1.size(), nr_cols1 = mat1.front().size(), nr_cols2 = mat2.front().size();
        vector<vector<ll>> res_mat(nr_lines1, vector<ll>(nr_cols2));
        for (int i = 0; i < nr_lines1; ++i)
        {
            for (int j = 0; j < nr_cols2; ++j)
            {
                for (int k = 0; k < nr_cols1; ++k)
                {
                    res_mat[i][j] = mod(res_mat[i][j] + mat1[i][k] * mat2[k][j]);
                }
            }
        }
        return res_mat;
    };

    auto fast_exp = [&](vector<vector<ll>> mat, int exp) -> vector<vector<ll>>
    {
        const int nr_lines(mat.size());
        vector<vector<ll>> res_mat(nr_lines, vector<ll>(nr_lines));
        for (int i = 0; i < nr_lines; ++i)
        {
            res_mat[i][i] = 1;
        }
        while (exp)
        {
            if (exp & 1)
            {
                res_mat = move(matrix_mult(res_mat, mat));
            }
            mat = move(matrix_mult(mat, mat));
            exp >>= 1;
        }
        return res_mat;
    };

    vector<vector<ll>> rec_mat = {{1, 0, 0, 0, A, B, C},
                                  {0, A, B, C, 0, 0, 0},
                                  {0, 1, 0, 0, 0, 0, 0},
                                  {0, 0, 0, 1, 0, 0, 0},
                                  {0, A, B, C, A, B, C},
                                  {0, 1, 0, 0, 1, 0, 0},
                                  {0, 0, 0, 1, 0, 0, 1}};
    rec_mat = move(fast_exp(rec_mat, N - 2));
    vector<vector<ll>> res_mat{{mod(X1 * 1 + X2 * 2)},
                               {X2},
                               {X1},
                               {1},
                               {mod((2 + 1) * X2)},
                               {mod((2 + 1) * X1)},
                               {(2 + 1)}};
    res_mat = move(matrix_mult(rec_mat, res_mat));

    cout << res_mat.front().front();
}
