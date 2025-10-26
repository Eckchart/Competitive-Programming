#include <fstream>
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
#include <tuple>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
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


int col_at_line(int beg_line, int beg_col, int res_line, const vector<int> nr_chrs)
{
    int cur_col = beg_col;
    int next_line = beg_line > res_line ? -1 : 1;
    for (; beg_line != res_line; beg_line += next_line)
    {
        cur_col = min(cur_col, nr_chrs[beg_line + next_line] + 1);
    }

    return cur_col;
}


int main()
{
    ifstream cin("input.txt");
    ofstream cout("output.txt");

    int n;
    cin >> n;
    vector<int> nr_chrs(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> nr_chrs[i];
    }
    int r1, c1, r2, c2;
    cin >> r1 >> c1 >> r2 >> c2;

    int min_nr_moves = 1e9;
    for (int cur_line = 1; cur_line <= n; ++cur_line)
    {
        int cur_res = abs(r1 - cur_line) + abs(r2 - cur_line);

        // abs(r1 - cur_line) moves to get to 'cur_line'.
        int col_to_cur_line = col_at_line(r1, c1, cur_line, nr_chrs);
        
        // abs(r2 - cur_line) moves to get to 'r2'.
        int col_to_req_line = col_at_line(cur_line, col_to_cur_line, r2, nr_chrs);

        cur_res += abs(col_to_req_line - c2);
        min_nr_moves = min(min_nr_moves, cur_res);
    }

    cout << min_nr_moves;
}
