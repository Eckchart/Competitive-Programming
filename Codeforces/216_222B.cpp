#include <iostream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n, m, k;
    cin >> n >> m >> k;

    vector<vector<int>> table(n + 1, vector<int>(m + 1));
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            cin >> table[i][j];
        }
    }

    vector<int> init_row(n + 1), init_col(m + 1);
    for (int i = 1; i <= n; ++i)
    {
        init_row[i] = i;
    }
    for (int j = 1; j <= m; ++j)
    {
        init_col[j] = j;
    }

    while (k--)
    {
        static char type;
        int x, y;
        cin >> type >> x >> y;

        switch (type)
        {
        case 'c':
            swap(init_col[x], init_col[y]);

            break;
        case 'r':
            swap(init_row[x], init_row[y]);

            break;

        default:
            cout << table[init_row[x]][init_col[y]] << "\n";
        }
    }
}
