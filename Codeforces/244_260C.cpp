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
int n, x;


inline int my_mod(const int nr, const int m = n)
{
    return (nr % m + m) % m;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> n >> x;
    --x;

    vector<LL> nrs(n);
    int min_nr = 1e9;
    for (LL &nr : nrs)
    {
        cin >> nr;
        min_nr = min(min_nr, (int)nr);
    }

    for (LL &nr : nrs)
    {
        nr -= min_nr;
    }
    LL beg_nr = (LL)min_nr * n;

    for (; nrs[x]; --nrs[x], x = my_mod(x - 1), ++beg_nr)
        ;
    nrs[x] = beg_nr;

    for (const LL &nr : nrs)
    {
        cout << nr << " ";
    }
}
