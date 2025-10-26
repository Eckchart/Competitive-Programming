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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    ifstream cin("input.txt");
    ofstream cout("output.txt");
    char s[10001];

    int line = 0;
    while (cin >> s)
    {
        ++line;
        const int len = strlen(s);

        int nr_min = 0, cnt_init['z' + 1]{};
        memset(cnt_init, 0, sizeof cnt_init);
        for (int i = 0; i < len; ++i)
        {
            assert('a' <= s[i] && s[i] <= 'z');
            if (++cnt_init[s[i]] == 1)
            {
                ++nr_min;
            }
        }

        int i = 0, j = 0, cur_nr_diff = 0, res = 1e4, cur_cnt['z' + 1]{};
        memset(cur_cnt, 0, sizeof cur_cnt);
        for (; i < len && j < len; ++j)
        {
            assert(0 <= j && j < len);
            assert(cur_cnt[s[j]] >= 0);
            if (++cur_cnt[s[j]] == 1 && ++cur_nr_diff == nr_min)
            {
                while (true)
                {
                    res = min(res, j - i + 1);
                    assert(0 <= i && i < len);
                    assert(cur_cnt[s[i]] >= 0);
                    assert(i <= j);
                    if (--cur_cnt[s[i++]] == 0)
                    {
                        --cur_nr_diff;
                        break;
                    }
                }
            }
        }

        cout << res;
        cout << "\n";
    }
}
