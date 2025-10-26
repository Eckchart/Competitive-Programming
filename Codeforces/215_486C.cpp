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
int n, p;


inline int get_min(const char &cur_chr, const char &res_chr)
{
    return min(abs(cur_chr - res_chr), 26 - abs(cur_chr - res_chr));
}


int get_res(const string &str)
{
    int first = 0, last = 0, res = 0;
    for (int i = 1; i <= n / 2; ++i)
    {
        if (str[i] != str[n - i + 1])
        {
            if (first == 0)
            {
                first = i;
            }
            last = i;

            res += get_min(str[i], str[n - i + 1]);
        }
    }

    return (res + max(last, p) - min(first, p) + (p > first && p < last) * min(p - first, last - p)) * !!res;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> n >> p;
    string str;
    cin >> str;

    if (p > n / 2 + (n % 2))
    {
        // Check official editorial to see where this comes from (and why),
        // but after that it's pretty logical and easy to understand, imho.
        reverse(begin(str), end(str));
        p = n - p + 1;
    }
    str = "?" + str;
    
    cout << get_res(str);
}
