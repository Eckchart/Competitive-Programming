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
    cout.precision(7);
    cout.setf(ios::fixed);

    int M, W, C;

    while (cin >> M >> W >> C && M + W)
    {
        LD p = (LD)M / (M + W);

        // The answer is actually
        // 'sum {i = 0, floor(C / 2)} binomial(C, 2i) * p^(2i) * (1 - p)^(C - 2i)',
        // where 'p' is the probability of selecting a man out of the M + W people
        // at the party => p = M/(M + W).
        cout << (powl(1 - 2 * p, C) + 1) / 2 << "\n";
    }
}
