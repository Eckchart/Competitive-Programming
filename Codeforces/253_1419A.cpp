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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;
        string s;
        cin >> s;
        s = '?' + s;

        int nr_odd_on_odd = 0, nr_odd_on_even = 0;
        for (int i = 1; i <= n; ++i)
        {
            if (i % 2)
            {
                nr_odd_on_odd += (s[i] - '0') % 2;
            }
            else
            {
                nr_odd_on_even += (s[i] - '0') % 2;
            }
        }

        if (n % 2)
        {
            cout << (nr_odd_on_odd > 0 ? "1\n" : "2\n");
        }
        else
        {
            cout << (nr_odd_on_even == n / 2 ? "1\n" : "2\n");
        }
    }
}
