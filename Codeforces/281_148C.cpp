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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, a, b;
    cin >> n >> a >> b;
    if (b == 0 && n > 1)
    {
        if (a == --n)
        {
            cout << "-1";
            return 0;
        }
        cout << "1 ";
    }
    n -= a + b;

    int cur_pow2 = 1;
    for (; b--; cur_pow2 *= 2)
    {
        cout << cur_pow2 << " ";
    }
    for (; a--; ++cur_pow2)
    {
        cout << cur_pow2 << " ";
    }
    while (n--)
    {
        cout << cur_pow2 << " ";
    }
}
