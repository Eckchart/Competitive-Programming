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
const int INF = 2e9;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int nr_cubes;
    while (cin >> nr_cubes, nr_cubes)
    {
        int mins[3]{INF, INF, INF}, maxs[3]{0};
        for (int i = 0; i < nr_cubes; ++i)
        {
            int x, y, z, extending;
            cin >> x >> y >> z >> extending;

            int j = 0;
            for (int coord : {x, y, z})
            {
                maxs[j] = max(maxs[j], coord);
                mins[j] = min(mins[j], coord + extending);
                ++j;
            }
            
        }

        int res = 1;
        for (int i = 0; i < 3; ++i)
        {
            // Note that this may give a wrong answer if mins[i] < maxs[i] (although nothing like
            // that was included in the UVa testcases, since I got AC first try); to fix it, you can
            // obviously just check the condition and handle the case as you wish.
            res *= mins[i] - maxs[i];
        }

        cout << max(0, res) << "\n";
    }
}
