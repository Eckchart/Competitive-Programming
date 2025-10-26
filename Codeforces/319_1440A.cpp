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

    int t;
    cin >> t;

    while (t--)
    {
        int n, c0, c1, h;
        string s;
        cin >> n >> c0 >> c1 >> h >> s;

        int res = 0;
        if (h + c0 < c1)  // change all 1 to 0
        {
            for (const char chr : s)
            {
                if (chr == '1')
                {
                    res += h + c0;
                }
                else
                {
                    res += c0;
                }
            }
        }
        else if (h + c1 < c0)  // change all 0 to 1
        {
            for (const char chr : s)
            {
                if (chr == '0')
                {
                    res += h + c1;
                }
                else
                {
                    res += c1;
                }
            }
        }
        else  // don't change anything
        {
            for (const char chr : s)
            {
                res += chr == '0' ? c0 : c1;
            }
        }

        cout << res << "\n";
    }
}
