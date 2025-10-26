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
        int a, b;
        string s;
        cin >> a >> b >> s;
        int len = s.size();

        int first_1, last_1;
        for (first_1 = 0; first_1 < len && s[first_1] == '0'; ++first_1)
            ;
        if (first_1 == len)  // If there are only zeroes.
        {
            cout << "0\n";
            continue;
        }
        for (last_1 = len - 1; ~last_1 && s[last_1] == '0'; --last_1)
            ;
        
        int res = 0, nr_zeroes = 0, last_nr_zeroes = 0;
        for (int i = first_1; i <= last_1; ++i)
        {
            for (; i <= last_1 && s[i] == '1'; ++i)
                ;
            for (; i <= last_1 && s[i] == '0'; ++i, ++nr_zeroes, ++last_nr_zeroes)
                ;
            if (i <= last_1 && a < last_nr_zeroes * b)
            {
                res += a + (nr_zeroes - last_nr_zeroes) * b;
                nr_zeroes = 0;
            }
            last_nr_zeroes = 0;
        }
        res += a + nr_zeroes * b;

        cout << res << "\n";
    }
}
