#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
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
using pld = pair<LD, LD>;
const int DIM = 1e9;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n, m;
    cin >> n >> m;

    vector<int> vert_lines(n);
    for (int &vert_line : vert_lines)
    {
        cin >> vert_line;
    }
    sort(begin(vert_lines), end(vert_lines));
    vert_lines.emplace_back(DIM);

    vector<int> hor_lines;
    int res = 0, max_col2 = 0;
    while (m--)
    {
        int col1, col2, row;
        cin >> col1 >> col2 >> row;

        if (col1 == 1)
        {
            if (col2 == DIM)
            {
                ++res;
            }
            max_col2 = max(max_col2, col2);
        }
    }
    res += -(lower_bound(vert_lines.rbegin(), vert_lines.rend(), max_col2, greater<int>()) - vert_lines.rend());

    cout << res;
}
