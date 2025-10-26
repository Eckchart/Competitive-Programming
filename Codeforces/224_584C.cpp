#include <iostream>
#include <fstream>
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
using pld = pair<LD, LD>;


inline char get_diff(const char chr1, const char chr2)
{
    if (chr1 != 'a' && chr2 != 'a')
    {
        return 'a';
    }
    if (chr1 != 'b' && chr2 != 'b')
    {
        return 'b';
    }
    return 'c';
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n, t;
    cin >> n >> t;
    vector<string> strs(2);
    cin >> strs[0] >> strs[1];

    int nr_diff_poss = 0;
    string res(n, '?');
    vector<int> diff_poss, non_diff_poss;
    for (int i = 0; i < n; ++i)
    {
        if (strs[0][i] != strs[1][i])
        {
            diff_poss.emplace_back(i);
            ++nr_diff_poss;
        }
        else
        {
            non_diff_poss.emplace_back(i);
            res[i] = strs[0][i];
        }
    }

    if (t <= (nr_diff_poss - 1) / 2)
    {
        if (strs[0] == strs[1] && t == 0)
        {
            cout << strs[0];  // Or strs[1], obvs.
        }
        else
        {
            cout << "-1";
        }
        return 0;
    }

    bool str = 0;
    int nr_diff_chrs[2] = {0, 0};
    for (const int &pos : diff_poss)
    {
        res[pos] = strs[str][pos];

        str ^= 1;
        ++nr_diff_chrs[str];
    }
    if (nr_diff_chrs[0] != nr_diff_chrs[1])
    {
        const int &pos = diff_poss.back();
        res[pos] = get_diff(strs[0][pos], strs[1][pos]);
        diff_poss.pop_back(), --nr_diff_poss;
        
        nr_diff_chrs[0] = nr_diff_chrs[1];
    }

    for (int i = 0; i < non_diff_poss.size() && nr_diff_chrs[0] < t; ++i)
    {
        const int &pos = non_diff_poss[i];

        res[pos] = get_diff(strs[0][pos], strs[0][pos]);

        ++nr_diff_chrs[0], ++nr_diff_chrs[1];
    }

    for (int i = 0; nr_diff_chrs[0] < t || nr_diff_chrs[1] < t; ++i)
    {
        // Yes, 'i' is always < 'nr_diff_poss' for every iteration
        // of this 'for' block (if we enter it at all and until we
        // exit it).
        const int &pos = diff_poss[i];

        if (res[pos] == strs[0][pos])
        {
            ++nr_diff_chrs[0];
        }
        else
        {
            ++nr_diff_chrs[1];
        }
        res[pos] = get_diff(strs[0][pos], strs[1][pos]);
    }

    cout << res;
}
