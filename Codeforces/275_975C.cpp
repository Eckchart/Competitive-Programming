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
    cout.tie(0);

    int n, q;
    cin >> n >> q;

    vector<LL> pref(n);
    for (int i = 0; i < n; ++i)
    {
        cin >> pref[i];

        if (i)
        {
            pref[i] += pref[i - 1];
        }
    }

    while (q--)
    {
        static LL offset = 0;
        LL k;
        cin >> k;

        int idx_first_still_alive = upper_bound(begin(pref), end(pref), k + offset) - begin(pref);
        if (idx_first_still_alive == n)
        {
            offset = 0;
            cout << n << "\n";
        }
        else
        {
            offset += k;
            cout << n - idx_first_still_alive << "\n";
        }
    }
}
