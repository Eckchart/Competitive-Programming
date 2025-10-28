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


inline bool is_in_range(LL spire, LL nr)
{
    return (2 * spire - 3) * (2 * spire - 3) < nr && nr <= (2 * spire - 1) * (2 * spire - 1);
}


void print_res(LL nr, LL SZ)
{
    LL beg = 2, end = SZ, spire;
    while (beg <= end)
    {
        spire = beg + (end - beg) / 2;

        if (is_in_range(spire, nr))
        {
            break;
        }
        if (nr > (2 * spire - 1) * (2 * spire - 1))
        {
            beg = spire + 1;
        }
        else
        {
            end = spire - 1;
        }
    }

    LL min_val = (2 * spire - 3) * (2 * spire - 3) + 1;
    int nr_spire_elems = 2 * spire - 1;

    pii res;
    pll top = {min_val, min_val + nr_spire_elems - 2};
    pll left = {top.second, top.second + nr_spire_elems - 1};
    pll bot = {left.second, left.second + nr_spire_elems - 1};
    pll right = {bot.second, bot.second + nr_spire_elems - 1};

    if (top.first <= nr && nr <= top.second)
    {
        res.first = SZ / 2 + spire;
        const int col_min_val = res.first - 1;
        res.second = col_min_val - (nr - top.first);
    }
    else if (left.first <= nr && nr <= left.second)
    {
        res.second = (SZ + 1) / 2 - spire + 1;
        const int line_min_val = SZ + 1 - res.second;
        res.first = line_min_val - (nr - left.first);
    }
    else if (bot.first <= nr && nr <= bot.second)
    {
        res.first = (SZ + 1) / 2 - spire + 1;
        const int col_min_val = res.first;
        res.second = col_min_val + nr - bot.first;
    }
    else
    {
        res.second = SZ / 2 + spire;
        const int line_min_val = SZ + 1 - res.second;
        res.first = line_min_val + nr - right.first;
    }

    cout << "Line = " << res.first << ", column = " << res.second << ".\n";
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    LL SZ, P;
    while (cin >> SZ >> P && (SZ || P))    
    {
        if (P == 1)
        {
            cout << "Line = " << (SZ + 1) / 2 << ", column = " << (SZ + 1) / 2 << ".\n";
        }
        else
        {
            print_res(P, SZ);
        }
    }
}
