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
const int MAX_N = 1e2, MAX_K = 1e1, M = 1e8;
int n1, n2, k1, k2;
int mem[MAX_N + 1][MAX_N + 1][MAX_K + 1][2];


// solve(a, b, c, x) - nr. of beautiful arrangements of soldiers, given that we have 'a' footmen and 'b' horsemen,
// and the last 'c' soldiers (placed) are *all* of type 'x' (if x = 0, that means they are footmen, otherwise (if x = 1),
// that means they are horsemen).
int solve(const int rem1, const int rem2, const int nr_last, const bool type_last)  // type_last = 0 if footman, else 1.
{
    if (rem1 == 0 && rem2 == 0)
    {
        return 1;
    }

    int &res = mem[rem1][rem2][nr_last][type_last];
    if (~res)
    {
        return res;
    }
    res = 0;

    if (rem1 && (type_last == 1 || nr_last + 1 <= k1))  // put footman (0)
    {
        res = (res + solve(rem1 - 1, rem2, type_last == 0 ? nr_last + 1 : 1, 0)) % M;
    }
    if (rem2 && (type_last == 0 || nr_last + 1 <= k2))  // put horseman (1)
    {
        res = (res + solve(rem1, rem2 - 1, type_last == 1 ? nr_last + 1 : 1, 1)) % M;
    }

    return res;
}


int main()
{
    memset(mem, -1, sizeof mem);
    
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n1 >> n2 >> k1 >> k2;

    // Doesn't matter if we call it with 'type_last' = 0 or 'type_last' = 1
    // (not hard to see).
    cout << solve(n1, n2, 0, 0);
}
