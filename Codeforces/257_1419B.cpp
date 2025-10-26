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


LL get_tot_nr(const LL staircase_nr)
{
    return (staircase_nr * (staircase_nr + 1)) / 2;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        LL x;
        cin >> x;

        int res = 0;
        for (LL cur_staircase = 2; ; cur_staircase += cur_staircase & -cur_staircase)
        {
            x -= get_tot_nr(cur_staircase - 1);
            if (x < 0)
            {
                break;
            }
            ++res;
        }

        cout << res << "\n";
    }
}
