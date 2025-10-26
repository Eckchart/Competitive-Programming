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
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
const int MAX_NR_DIGITS = 1e6;


inline int my_mod(const int a, const int m)
{
    return (a % m + m) % m;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string nr;
    int a, b;
    cin >> nr >> a >> b;
    int nr_digits = nr.size();

    vector<int> rem_left(nr_digits), rem_right(nr_digits);
    bitset<2> is_div[MAX_NR_DIGITS];  // 'is_divisible'
    for (int i = 0, cur_nr = 0; i < nr_digits - 1; ++i)  // Calc. left.
    {
        cur_nr = my_mod(10 * cur_nr + nr[i] - '0', a);
        if (cur_nr == 0)
        {
            is_div[i][0] = 1;
        }
    }
    for (int i = nr_digits - 1, cur_pow10 = 1, cur_nr = 0; i > 0; --i)  // Calc. right.
    {
        cur_nr = my_mod(cur_pow10 * (nr[i] - '0') + cur_nr, b);
        if (cur_nr == 0 && nr[i] != '0')
        {
            is_div[i][1] = 1;
        }
        cur_pow10 = my_mod(cur_pow10 * 10, b);
    }

    for (int i = 0; i < nr_digits - 1; ++i)
    {
        if (is_div[i][0] && is_div[i + 1][1])
        {
            const string left = nr.substr(0, i + 1);
            const string right = nr.substr(i + 1);
            cout << "YES\n" + left + "\n" + right;

            return 0;
        }
    }
    cout << "NO";
}
