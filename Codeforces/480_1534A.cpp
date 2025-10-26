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

    int t;
    cin >> t;

    while (t--)
    {
        int n, m;
        cin >> n >> m;

        char A[50][51];
        for (int i = 0; i < n; ++i)
        {
            cin >> A[i];
        }

        vector<vector<char>> chessboard1(n, vector<char>(m));
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < m; ++j)
            {
                if (i % 2)
                {
                    chessboard1[i][j] = j % 2 ? 'R' : 'W';
                }
                else
                {
                    chessboard1[i][j] = j % 2 ? 'W' : 'R';
                }
            }
        }
        vector<vector<char>> chessboard2(n, vector<char>(m));
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < m; ++j)
            {
                if (i % 2)
                {
                    chessboard2[i][j] = j % 2 ? 'W' : 'R';
                }
                else
                {
                    chessboard2[i][j] = j % 2 ? 'R' : 'W';
                }
            }
        }

        bool cond;
        for (int k = 0; k < 2; ++k, chessboard1 = move(chessboard2))
        {
            cond = true;
            for (int i = 0; i < n && cond; ++i)
            {
                for (int j = 0; j < m && cond; ++j)
                {
                    cond &= !(A[i][j] != '.' && A[i][j] != chessboard1[i][j]);
                }
            }
            if (cond)
            {
                cout << "YES\n";
                for (int i = 0; i < n; ++i)
                {
                    for (int j = 0; j < m; ++j)
                    {
                        cout << chessboard1[i][j];
                    }
                    cout << "\n";
                }
                break;
            }
        }

        if (!cond)
        {
            cout << "NO\n";
        }
    }
}
