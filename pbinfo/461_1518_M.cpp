#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
vector<pi> to_change;
int len_to_change;
ifstream fin("sudoku.in");
ofstream fout("sudoku.out");


inline pi get_square_beg(const pi &pos)
{
    return {3 * (pos.first / 3), 3 * (pos.second / 3)};
}


inline bool is_ok(const int mat[9][9])
{
    for (int i = 0; i < 9; ++i)
    {
        for (int j = 0; j < 9; ++j)
        {
            int max_occ{}, occ[10]{};

            // is_ok_line.
            for (int line = 0; line < 9 && max_occ <= 1; ++line)
            {
                max_occ = max(max_occ, ++occ[mat[line][j]]);
            }

            // is_ok_col.
            for (int col = 0; col < 9 && max_occ <= 2; ++col)
            {
                if (col == j)
                {
                    continue;
                }

                max_occ = max(max_occ, ++occ[mat[i][col]]);
            }

            if (max_occ != 2)
            {
                return false;
            }
        }
    }

    // is_ok_square.
    for (int square_idx = 0; square_idx < 9; ++square_idx)
    {
        const pi beg_pos = {3 * (square_idx / 3), 3 * (square_idx % 3)};
        int max_occ{}, occ[10]{};
        for (int i = beg_pos.first; i < beg_pos.first + 3; ++i)
        {
            for (int j = beg_pos.second; j < beg_pos.second + 3; ++j)
            {
                max_occ = max(max_occ, ++occ[mat[i][j]]);
            }
        }

        if (max_occ != 1)
        {
            return false;
        }
    }

    return true;
}


void solve(const int idx, int mat[9][9])
{
    if (idx == len_to_change)
    {
        if (is_ok(mat))
        {
            for (int i = 0; i < 9; ++i)
            {
                for (int j = 0; j < 9; ++j)
                {
                    fout << mat[i][j] << " ";
                }
                fout << '\n';
            }
            exit(0);
        }

        return;
    }

    const pi &cur_pos = to_change[idx];
        /* assert(mat[cur_pos.first][cur_pos.second] == 0); */
    bool is_used[10]{};
    for (int cur_line = 0; cur_line < 9; ++cur_line)
    {
        is_used[mat[cur_line][cur_pos.second]] = true;
    }
    for (int cur_col = 0; cur_col < 9; ++cur_col)
    {
        is_used[mat[cur_pos.first][cur_col]] = true;
    }

    const auto square_beg = get_square_beg(cur_pos);
    for (int cur_line = square_beg.first; cur_line < square_beg.first + 3; ++cur_line)
    {
        for (int cur_col = square_beg.second; cur_col < square_beg.second + 3; ++cur_col)
        {
            is_used[mat[cur_line][cur_col]] = true;
        }
    }

    for (int nr = 1; nr <= 9; ++nr)
    {
        if (!is_used[nr])
        {
            mat[cur_pos.first][cur_pos.second] = nr;
            solve(idx + 1, mat);
            mat[cur_pos.first][cur_pos.second] = 0;
        }
    }
}


int main()
{
    int mat[9][9];
    for (int i = 0; i < 9; ++i)
    {
        for (int j = 0; j < 9; ++j)
        {
            fin >> mat[i][j];

            if (mat[i][j] == 0)
            {
                to_change.push_back({i, j});
                ++len_to_change;
            }
        }
    }

    solve(0, mat);
}
