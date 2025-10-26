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

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<int> nrs(n);
        int max_nr = 0;
        for (int &nr : nrs)
        {
            cin >> nr;

            max_nr = max(max_nr, nr);
        }

        int res_idx = -1;
        for (int i = 0; i < n; ++i)
        {
            if (nrs[i] == max_nr && ((i > 0 && nrs[i - 1] != max_nr) || (i < n - 1 && nrs[i + 1] != max_nr)))
            {
                res_idx = i + 1;
                break;
            }
        }

        cout << res_idx << '\n';
    }
}
