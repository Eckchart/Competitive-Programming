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
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;


inline int pos(const char &chr)
{
    return chr - 96;
}


int solve(const int cur_dig_pos, const int p, string &str)
{
    if (cur_dig_pos == -1)
    {
        return -1;
    }

    for (int i = 1; i <= 3; ++i)
    {
        if (pos(str[cur_dig_pos]) + i > p)
        {
            str[cur_dig_pos] = 'a';
            return solve(cur_dig_pos - 1, p, str);
        }
        bool cond = true;
        for (int j = 1; j <= min(2, cur_dig_pos); ++j)
        {
            cond &= str[cur_dig_pos] + i != str[cur_dig_pos - j];
        }
        if (cond)
        {
            str[cur_dig_pos] += i;
            return cur_dig_pos;
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, p;
    string s;
    cin >> n >> p >> s;

    // 'index_last_modified'.
    const int idx_last_mod = solve(n - 1, p, s);
    if (~idx_last_mod)
    {
        // Fix the string, if needed.
        for (int i = idx_last_mod; i < n; ++i)
        {
            bool ok = false;
            for (int j = 0; j <= 2; ++j)
            {
                bool cond = true;
                for (int k = 1; k <= min(2, i); ++k)
                {
                    cond &= s[i] + j != s[i - k];
                }
                if (cond)
                {
                    ok = true;
                    s[i] += j;
                    break;
                }
            }
        }

        cout << s;
    }
    else
    {
        cout << "NO";
    }
}
