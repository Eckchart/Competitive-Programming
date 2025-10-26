#include <iostream>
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
#include <cctype>
#include <cstring>
#include <cmath>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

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
        sort(begin(nrs), end(nrs));
        if (n == 2)
        {
            if (nrs.back() - nrs.front() > 1)
            {
                cout << "NO\n";
            }
            else
            {
                cout << "YES\n";
            }
            continue;
        }

        bool yes = true;
        for (int i = 0; i < n && yes; ++i)
        {
            if (i != 0 && i != n - 1 && (nrs[i] - nrs[i - 1] > 1 || nrs[i + 1] - nrs[i] > 1))
            {
                yes = false;
            }
        }

        cout << (yes ? "YES\n" : "NO\n");
    }
}
