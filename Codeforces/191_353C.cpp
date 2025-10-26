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
    vector<int> pref(n);
    partial_sum(begin(nrs), end(nrs), begin(pref));

    string m;
    cin >> m;

    int max_stop_sum = 0, sum_so_far = 0;
    for (int i = m.size() - 1; ~i; --i)
    {
        for (; ~i && m[i] == '0'; --i)
            ;
        if (i == -1)
        {
            break;
        }
        if (i)
        {
            max_stop_sum = max(max_stop_sum, pref[i - 1] + sum_so_far);
        }
        sum_so_far += nrs[i];
    }

    cout << max(max_stop_sum, sum_so_far);
}


// Not hard to see this program still works even if 'm' is composed of zeroes only
// (i.e. if the answer to the problem is 0).
