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
#include <forward_list>
#include <array>
#include <cctype>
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
const LL INF = 1E18;


inline string reversed(string str)
{
    reverse(begin(str), end(str));
    return str;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;
    
    vector<int> energy(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> energy[i];
    }
    vector<string> strs(n + 1), rev_strs(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> strs[i];

        rev_strs[i] = reversed(strs[i]);
    }

    vector<vector<LL>> dear_dp(n + 1, vector<LL>(2, INF));
    dear_dp[1][0] = 0;
    dear_dp[1][1] = energy[1];

    for (int i = 2; i <= n; ++i)
    {
        // i-th string *NOT* reversed (j = 0), (i - 1)-th string *NOT* reversed (j = 0).
        if (strs[i - 1] <= strs[i])
        {
            dear_dp[i][0] = dear_dp[i - 1][0];
        }

        // i-th string *NOT* reversed (j = 0), (i - 1)-th string *REVERSED* (j = 1).
        if (rev_strs[i - 1] <= strs[i])
        {
            dear_dp[i][0] = min(dear_dp[i][0], dear_dp[i - 1][1]);
        }

        // i-th string *REVERSED* (j = 1), (i - 1)-th string *NOT* reversed (j = 0).
        if (strs[i - 1] <= rev_strs[i])
        {
            dear_dp[i][1] = dear_dp[i - 1][0] + energy[i];
        }

        // i-th string *REVERSED* (j = 1), (i - 1)-th string *REVERSED* (j = 1).
        if (rev_strs[i - 1] <= rev_strs[i])
        {
            dear_dp[i][1] = min(dear_dp[i][1], dear_dp[i - 1][1] + energy[i]);
        }
    }

    LL res = min(dear_dp[n][0], dear_dp[n][1]);
    cout << (res == INF ? -1 : res);
}
