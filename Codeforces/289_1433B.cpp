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

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<int> nrs(n);
        for (int &nr : nrs)
        {
            cin >> nr;
        }

        int i, j;
        for (i = 0; i < n && nrs[i] == 0; ++i)
            ;
        for (j = n - 1; j > i && nrs[j] == 0; --j)
            ;
        int res = 0;
        for (int k = i + 1; k < j; ++k)
        {
            res += !nrs[k];
        }

        cout << res << "\n";
    }
}
