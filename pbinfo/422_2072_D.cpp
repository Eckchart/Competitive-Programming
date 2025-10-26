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

    int N, M;
    cin >> N >> M;

    int num_fac = max(N, M), denom_fac1 = min(N - 1, M - 1), denom_fac2 = N + M - 2;
    LD res = 1;
    while ((denom_fac2 || denom_fac1) && num_fac <= N + M - 2)
    {
        res *= num_fac++;

        for (; denom_fac2 && res >= 2; --denom_fac2, res /= 2)
            ;
        for (; denom_fac1 && res >= denom_fac1; res /= denom_fac1--)
            ;
    }
    for (; denom_fac2; --denom_fac2, res /= 2)
        ;
    for (; denom_fac1; res /= denom_fac1--)
        ;

    cout << res;
}
