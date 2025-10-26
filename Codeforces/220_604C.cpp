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


int get_res(const char beg_digit, const string str, const int n)
{
    char next_searched_digit = beg_digit;
    int res = 0, dist_last_powah = 0;
    bool used_powah = false, ok = false;
    for (int i = 0; i < n; ++i, dist_last_powah += ok)
    {
        if (dist_last_powah == 2)
        {
            used_powah = true;
        }

        if (str[i] == next_searched_digit || !used_powah)
        {
            if (str[i] != next_searched_digit)
            {
                ok = true;
                dist_last_powah = 0;
            }
            
            ++res;
            next_searched_digit ^= 1;
        }
    }

    return res;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;
    string str;
    cin >> str;

    cout << max(get_res('0', str, n), get_res('1', str, n));
}
