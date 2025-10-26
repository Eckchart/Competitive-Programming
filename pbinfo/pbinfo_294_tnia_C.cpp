#include <fstream>
#include <iostream>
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
#include <tuple>
#include <forward_list>
#include <array>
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
using pld = pair<LD, LD>;


int main()
{
    ifstream cin("tnia.in");
    ofstream cout("tnia.out");

    int n, m;
    cin >> n >> m;
    
    vector<LL> heights(n + 1);
    for (int col = 1; col <= n; ++col)
    {
        cin >> heights[col];
    }
    vector<LL> pref(n + 1);
    partial_sum(begin(heights), end(heights), begin(pref));

    int q;
    cin >> q;
    
    while (q--)
    {
        int A, B, C, D;
        cin >> A >> B >> C >> D;

        int pref_beg = lower_bound(begin(heights) + A, begin(heights) + C + 1, B) - begin(heights);
        int pref_end = lower_bound(begin(heights) + A, begin(heights) + C + 1, D) - begin(heights) - 1;

        LL res = pref[pref_end] - pref[pref_beg - 1];
        res -= (LL)(C - pref_beg + 1) * (B - 1);
        res += (LL)(C - pref_end) * D;

        cout << res << "\n";
    }
}


// ID: #2434.
