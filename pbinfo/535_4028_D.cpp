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
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n;
    cin >> n;
    if (n <= 2)
    {
        cout << n;
        return 0;
    }
    const int M = 777013;

    auto matrix_mult = [&](const vector<vector<ll>> &mat1, const vector<vector<ll>> &mat2) -> vector<vector<ll>>
    {
        const int nr_lines1 = mat1.size(), nr_cols1 = mat1.front().size();
        const int nr_cols2 = mat2.front().size();
        vector<vector<ll>> res_mat(nr_lines1, vector<ll>(nr_cols2));
        for (int i = 0; i < nr_lines1; ++i)
        {
            for (int j = 0; j < nr_cols2; ++j)
            {
                for (int k = 0; k < nr_cols1; ++k)
                {
                    res_mat[i][j] = (res_mat[i][j] + mat1[i][k] * mat2[k][j]) % M;
                }
            }
        }
        return move(res_mat);
    };

    auto fast_exp = [&](vector<vector<ll>> A, int b) -> vector<vector<ll>>
    {
        vector<vector<ll>> res(A.size(), vector<ll>(A.front().size()));
        for (int i = 0; i < A.size(); ++i)
        {
            res[i][i] = 1;
        }
        while (b)
        {
            if (b & 1)
            {
                res = matrix_mult(res, A);
            }
            A = matrix_mult(A, A);
            b >>= 1;
        }
        return move(res);
    };

    vector<vector<ll>> const_mat{{1, 1, 1},
                                 {1, 0, 0},
                                 {0, 0, 1}};
    vector<vector<ll>> base_mat{{2},
                                {1},
                                {1}};
    cout << matrix_mult(fast_exp(const_mat, n - 2), base_mat)[0][0] << "\n";
}
