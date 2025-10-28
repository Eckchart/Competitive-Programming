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
const int MAX_RES = 60;
int n;
vector<pair<string, int>> strs;
 

// Typo intended.
bool can_haev(const int res)
{
    unordered_map<bitset<MAX_RES>, int> cnt;
    cnt.reserve(4 * (5e4 - n * res));
    cnt.max_load_factor(0.25);

    for (int i = 0; i < n; ++i)
    {
        const string &str = strs[i].first;
        const int len = strs[i].second;

        bitset<MAX_RES> cur_nr(str.substr(0, res));
        if (cnt[cur_nr] == i && ++cnt[cur_nr] == n)
        {
            return true;
        }
        for (int j = res; j < len; ++j)
        {
            cur_nr[res - 1] = 0;
            cur_nr <<= 1;
            cur_nr[0] = str[j] & 1;

            if (cnt[cur_nr] == i && ++cnt[cur_nr] == n)
            {
                return true;
            }
        }
    }

    return false;
}
 
 
int main()
{
    ifstream cin("subsecvente2.in");
    ofstream cout("subsecvente2.out");
 
    cin >> n;
 
    strs.resize(n);
    int right = MAX_RES;
    for (auto &str : strs)
    {
        cin >> str.first;

        for (char &chr : str.first)
        {
            chr = (chr & 1) + '0';
            ++str.second;
        }
        // Have to do this for cases like:
        /* 4
         * bbbbbbbbbbbb
         * bbbbbbbbbbbbbbb
         * bbbbbbbbbbbbbbbbb
         * bbbbbbbbbbbbbbb
         */
        // if 'b' is considered to be 0, or
        /* 4
         * aaaaaaaaaaaa
         * aaaaaaaaaaaaaaa
         * aaaaaaaaaaaaaaaaa
         * aaaaaaaaaaaaaaa
         */
        // if 'a' is considered to be 0, otherwise you get like 60 as a
        // result (or whatever maximum value you gave to the upper bound
        // variable for the binary search (named "right" in this program)).
        right = min(right, str.second);
    }
    
    // It's significantly harder if you try to get the result via a
    // linear search instead, maybe even impossible.
    // UPDATE: I think it's actually quite easy to get a *correct* solution
    // using linear search, it's just that it actually TLEs for the problem's
    // constraints (I think it barely surpasses the TL actually, but still), see:
    // https://infoarena.ro/job_detail/2677217.
    int left = 1, mid;
    while (left <= right)
    {
        mid = (left + right) / 2;

        if (can_haev(mid))
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }
 
    cout << right;
}
