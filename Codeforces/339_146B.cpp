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


int get_mask(int a)
{
    int mask = 0, cur_pow10 = 1;
    while (a)
    {
        if (a % 10 == 4 || a % 10 == 7)
        {
            mask += cur_pow10 * (a % 10);
            cur_pow10 *= 10;
        }
        a /= 10;
    }

    return mask;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int a, b;
    cin >> a >> b;

    for (++a; get_mask(a) != b; ++a)
        ;
    cout << a;
}
