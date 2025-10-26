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

    int n;
    ULL a, b;
    cin >> n >> a >> b;

    if (a >= (1ULL << 63))
    {
        if (a == (1ULL << 63))
        {
            cout << a;
        }
        return 0;
    }

    ULL cur_pow2;
    for (cur_pow2 = 1; cur_pow2 < a; cur_pow2 *= 2, cerr << cur_pow2 << endl)
        ;
    for (; n-- && cur_pow2 <= b; cur_pow2 += cur_pow2 & -cur_pow2)
    {
        cout << cur_pow2 << " ";
    }
}


// ID: #2579.
