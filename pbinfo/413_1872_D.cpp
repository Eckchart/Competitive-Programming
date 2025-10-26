#include <fstream>
#include <algorithm>
#include <string>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_N = 4e3;
short dp[MAX_N][MAX_N];


int main()
{
    ifstream cin("palin.in");
    ofstream cout("palin.out");

    int n;
    cin >> n;
    string rev_str;
    cin >> rev_str;
    string str = rev_str;
    reverse(begin(rev_str), end(rev_str));

    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            if (str[i] == rev_str[j])
            {
                dp[i][j] = i > 0 && j > 0 ? dp[i - 1][j - 1] + 1 : 1;
            }
            else
            {
                dp[i][j] = i > 0 && j > 0 ? max(dp[i - 1][j], dp[i][j - 1])
                           : i > 0 ? dp[i - 1][j]
                           : j > 0 ? dp[i][j - 1]
                           : 0;
            }
        }
    }

    cout << n - dp[n - 1][n - 1];
}


// I learnt something new, eh ??



// Alternative solution which calculates the result directly, based on some other recurrences/ideas.
// Here it's done with memoisation, which, I guess, is the reason why it's a bit slow and perhaps
// "risky" to implement with this TL, as it may not pass if it's not optimised enough (in this case,
// using a static C matrix (array of arrays) instead of a C++ matrix (vector of vectors) did the trick).
// I reckon it would be about as fast as the solution above if I implemented it with bottom-up DP, and,
// conversely, I reckon the solution above would be about as slow as *this* solution (with memoisation)
// if I implemented it with memoisation.

/*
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
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;
int mem[4000][4000];


int solve(const int i, const int j, const string &s)
{
    if (i > j)
    {
        return 0;
    }

    int &ret = mem[i][j];
    if (~ret)
    {
        return ret;
    }

    if (s[i] == s[j])
    {
        return ret = solve(i + 1, j - 1, s);
    }
    return ret = 1 + min(solve(i + 1, j, s), solve(i, j - 1, s));
}


int main()
{
    memset(mem, -1, sizeof mem);
    
    ifstream cin("palin.in");
    ofstream cout("palin.out");

    int n;
    string s;
    cin >> n >> s;

    cout << solve(0, n - 1, s);
}
*/