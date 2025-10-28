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

    int k;
    while (cin >> k)
    {
        vector<pii> sols;

        for (int y = k + 1; y <= 2 * k; ++y)
        {
            if ((y * k) % (y - k) == 0)
            {
                const int x = (y * k) / (y - k);
                
                sols.push_back({x, y});
            }
        }

        cout << sols.size() << "\n";
        for (const pii &sol : sols)
        {
            cout << "1/" << k << " = 1/" << sol.first << " + 1/" << sol.second << "\n";
        }
    }
}
