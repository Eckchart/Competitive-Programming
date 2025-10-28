#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <bitset>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_MAT_SIZE = 8;
const string &space_bet = "      ";
const string &heading = "SOLN       COLUMN\n #" + space_bet + "1 2 3 4 5 6 7 8\n";
bitset<MAX_MAT_SIZE + 1> any_on_right_diag, any_in_row, is_given_col;
bitset<2 * MAX_MAT_SIZE> any_on_left_diag;
vector<vector<int>> sols;
vector<int> cur_queens_pos(MAX_MAT_SIZE + 1);


void solve(const int &cur_col)
{
    if (cur_col == 9)
    {
        sols.emplace_back(cur_queens_pos);
        // No need to reset 'cur_queens_pos' here or anything!
        return;
    }

    if (is_given_col[cur_col])
    {
        solve(cur_col + 1);
        return;
    }

    for (int cur_row = 1; cur_row <= MAX_MAT_SIZE; ++cur_row)
    {
        if (!any_in_row[cur_row] && !any_on_right_diag[cur_row + cur_col] && !any_on_left_diag[MAX_MAT_SIZE + cur_row - cur_col])
        {
            cur_queens_pos[cur_col] = cur_row;
            any_in_row[cur_row] = any_on_right_diag[cur_row + cur_col] = any_on_left_diag[MAX_MAT_SIZE + cur_row - cur_col] = true;

            solve(cur_col + 1);

            any_in_row[cur_row] = any_on_right_diag[cur_row + cur_col] = any_on_left_diag[MAX_MAT_SIZE + cur_row - cur_col] = false;
            // No need to reset 'cur_queens_pos' here or anything!
        }
    }
}


inline void reset(const pii &first_queen)
{
    is_given_col[first_queen.second] = false;
    sols.clear();
    any_in_row.reset();
    any_on_right_diag.reset();
    any_on_left_diag.reset();
}


int main()
{
    cin.sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        cout << heading << "\n";

        pii first_queen;
        cin >> first_queen.first >> first_queen.second;
        cur_queens_pos[first_queen.second] = first_queen.first;

        any_in_row[first_queen.first] = any_on_right_diag[first_queen.first + first_queen.second]
                                      = any_on_left_diag[MAX_MAT_SIZE + first_queen.first - first_queen.second] = true;
        is_given_col[first_queen.second] = true;

        solve(1);

        for (int sol_nr = 1; sol_nr <= sols.size(); ++sol_nr)
        {
            cout << setw(2) << setfill(' ') << sol_nr << space_bet;
            for (int cur_col = 1; cur_col < MAX_MAT_SIZE; ++cur_col)
            {
                cout << sols[sol_nr - 1][cur_col] << " ";
            }
            cout << sols[sol_nr - 1][MAX_MAT_SIZE] << "\n";
        }

        if (t)
        {
            cout << "\n";
        }

        reset(first_queen);
    }
}
