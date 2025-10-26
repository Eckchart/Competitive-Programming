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
    sort(begin(nrs), end(nrs));

    vector<int> res_arr(n);
    int i, pos;
    for (i = 1, pos = 0; i < n; i += 2, ++pos)
    {
        res_arr[i] = nrs[pos];
    }
    for (i = 0; i < n; i += 2, ++pos)
    {
        res_arr[i] = nrs[pos];
    }

    int res_nr = 0;
    for (int i = 1; i < n - 1; i += 2)
    {
        if (res_arr[i] < res_arr[i - 1] && res_arr[i] < res_arr[i + 1])
        {
            ++res_nr;
        }
    }

    cout << res_nr << "\n";
    for (const int &res_nr : res_arr)
    {
        cout << res_nr << ' ';
    }
}


// Note: This works for both 1419D1 and 1419D2.
