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


int get_dig_sum(int x)
{
    int dig_sum = 0;
    while (x)
    {
        dig_sum += x % 10;
        x /= 10;
    }
    return dig_sum;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    ll n;
    cin >> n;

    for (int sx = 1; sx <= 157; ++sx)
    {
        if (sqrt(sx * sx + 4 * n) == floor(sqrt(sx * sx + 4 * n)))
        {
            const ll num = -sx + sqrt(sx * sx + 4 * n);
            if (num % 2 || sx != get_dig_sum(num / 2))
            {
                continue;
            }

            cout << num / 2;

            return 0;
        }
    }

    cout << "-1";
}
