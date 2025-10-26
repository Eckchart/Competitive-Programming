#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_k = 1e5;


int main()
{
    cin.sync_with_stdio(0);

    int n, m, k;
    cin >> n >> m >> k;
    vector<int> color_at_time(k + 1), col_time_row(n + 1), col_time_col(m + 1);

    for (int cur_time = 1; cur_time <= k; ++cur_time)
    {
        static int type;
        cin >> type;

        if (type == 1)
        {
            static int row;
            cin >> row;

            col_time_row[row] = cur_time;
        }
        else
        {
            static int col;
            cin >> col;

            col_time_col[col] = cur_time;
        }

        cin >> color_at_time[cur_time];
    }

    for (int cur_row = 1; cur_row <= n; ++cur_row)
    {
        for (int cur_col = 1; cur_col <= m; ++cur_col)
        {
            cout << color_at_time[max(col_time_row[cur_row], col_time_col[cur_col])] << " ";
        }
        cout << "\n";
    }
}
