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
        for (int &nr : nrs)
        {
            cin >> nr;
        }

        bool all_eq = true;
        pii two_diff{0, 0};
        for (int i = 0; i < n; ++i)
        {
            if (i < n - 1)
            {
                all_eq &= nrs[i] == nrs[i + 1];
            }
            if (nrs[i] != nrs[two_diff.first])
            {
                two_diff.second = i;
            }

        }
        if (all_eq)
        {
            cout << "NO\n";
            continue;
        }

        cout << "YES\n";
        for (int i = 1; i < n; ++i)
        {
            cout << i + 1 << " ";
            cout << (nrs[i] == nrs[two_diff.first] ? two_diff.second + 1 : two_diff.first + 1) << "\n";
        }
    }
}
