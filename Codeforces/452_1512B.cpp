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
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<string> field(n);
        pi pos_star1{-1, -1}, pos_star2;
        for (int i = 0; i < n; ++i)
        {
            cin >> field[i];

            for (int j = 0; j < n; ++j)
            {
                if (field[i][j] == '*')
                {
                    if (pos_star1.first == -1)
                    {
                        pos_star1 = {i, j};
                    }
                    else
                    {
                        pos_star2 = {i, j};
                    }
                }
            }
        }

        auto is_valid_pos = [&](const int i, const int j) -> bool
        {
            return i >= 0 && i < n && j >= 0 && j < n && field[i][j] != '*';
        };

        // same column
        if (pos_star1.second == pos_star2.second)
        {
            // left
            if (is_valid_pos(pos_star1.first, pos_star1.second - 1))
            {
                field[pos_star1.first][pos_star1.second - 1] = '*';
                field[pos_star2.first][pos_star2.second - 1] = '*';
            }

            // right
            else
            {
                field[pos_star1.first][pos_star1.second + 1] = '*';
                field[pos_star2.first][pos_star2.second + 1] = '*';
            }
        }

        // same row
        else if (pos_star1.first == pos_star2.first)
        {
            // up
            if (is_valid_pos(pos_star1.first - 1, pos_star1.second))
            {
                field[pos_star1.first - 1][pos_star1.second] = '*';
                field[pos_star2.first - 1][pos_star2.second] = '*';
            }

            // down
            else
            {
                field[pos_star1.first + 1][pos_star1.second] = '*';
                field[pos_star2.first + 1][pos_star2.second] = '*';
            }
        }

        // "general"
        //                          line1        ,  col2
        const pi intersection1 = {pos_star1.first, pos_star2.second};
        //                          line2        ,  col1
        const pi intersection2 = {pos_star2.first, pos_star1.second};
        field[intersection1.first][intersection1.second] = field[intersection2.first][intersection2.second] = '*';

        for (auto &row : field)
        {
            cout << row + "\n";
        }
    }
}
