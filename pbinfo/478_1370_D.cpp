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
const int M = 10111121;


int main()
{
    ifstream cin("pepeuri.in");
    ofstream cout("pepeuri.out");

    int n;
    cin >> n;

    auto mod = [&](const ll a) -> ll
    {
        return a % M;
    };

    auto matrix_mult = [&](const vector<vector<ll>> &mat1, const vector<vector<ll>> &mat2) -> vector<vector<ll>>
    {
        const int nr_lines1 = mat1.size(), nr_cols1 = mat1.front().size(),
                  nr_lines2 = mat2.size(), nr_cols2 = mat2.front().size();
        vector<vector<ll>> res_mat(nr_lines1, vector<ll>(nr_cols2));
        for (int i = 0; i < nr_lines1; ++i)
        {
            for (int j = 0; j < nr_cols2; ++j)
            {
                for (int k = 0; k < nr_cols1; ++k)
                {
                    res_mat[i][j] = mod(res_mat[i][j] + mod(mat1[i][k] * mat2[k][j]));
                }
            }
        }
        return res_mat;
    };

    auto fast_exp = [&](vector<vector<ll>> mat, int exp) -> vector<vector<ll>>
    {
        const int res_nr_lines = mat.size(), res_nr_cols = mat.front().size();
            /* assert(res_nr_lines == res_nr_cols); */
        vector<vector<ll>> res(res_nr_lines, vector<ll>(res_nr_cols));
        for (int i = 0; i < res_nr_lines; ++i)
        {
            res[i][i] = 1;
        }
        while (exp)
        {
            if (exp & 1)
            {
                res = move(matrix_mult(res, mat));
            }
            mat = move(matrix_mult(mat, mat));
            exp >>= 1;
        }
        return res;
    };

    auto is_perf_sq = [](const int nr) -> bool
    {
        static const int needed_perf_sqs[] = {0, 1, 4, 9, 16};
        return count(begin(needed_perf_sqs), end(needed_perf_sqs), nr);
    };

    vector<vector<ll>> rec_mat(10, vector<ll>(10));
    for (int i = 0; i < 10; ++i)
    {
        for (int j = 0; j < 10; ++j)
        {
            rec_mat[i][j] = is_perf_sq(i + j);
        }
    }
    rec_mat = move(fast_exp(rec_mat, n - 2));
    vector<vector<ll>> res_mat(10, vector<ll>(1));
    for (int i = 0; i < 10; ++i)
    {
        // 'j' is basically the first digit of the number, which obviously cannot be 0.
        for (int j = 1; j < 10; ++j)
        {
            res_mat[i][0] += is_perf_sq(i + j);
        }
    }
    res_mat = move(matrix_mult(rec_mat, res_mat));
    
    ll res{};
    for (int i = 0; i < 10; ++i)
    {
        res = mod(res + res_mat[i][0]);
    }
    cout << res;
}
