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
    cin >> n;

    vector<int> nrs(n);
    for (int &nr : nrs)
    {
        cin >> nr;
    }

    LL res = n;
    for (int i = 0; i < n - 1; ++i)
    {
        LL cur_nr_eq = 0;
        for (; i < n - 1 && nrs[i] == nrs[i + 1]; ++i, ++cur_nr_eq)
            ;
        ++cur_nr_eq;
        res += (cur_nr_eq * (cur_nr_eq - 1)) / 2;
    }

    cout << res;
}
