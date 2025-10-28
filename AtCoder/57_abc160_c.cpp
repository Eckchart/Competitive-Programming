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

    int K, N;
    cin >> K >> N;

    vector<int> nrs(N);
    for (int &nr : nrs)
    {
        cin >> nr;
    }
    int max_diff = 0;
    for (int i = 0; i < N - 1; ++i)
    {
        max_diff = max(max_diff, nrs[i + 1] - nrs[i]);
    }
    // Element at pos. 'N - 1' and element at pos. 0 are neighbours as well.
    max_diff = max(max_diff, K - nrs[N - 1] + nrs[0]);

    cout << K - max_diff;
}


// Important Note: (Assume N >= 3; the N = 2 case is pretty simple) if 'a' and 'b' are 2 values of
// the given numbers, and 'a' and 'b' are **NOT** the minimum and maximum values of the given numbers,
// then we **ALWAYS** need to go through the northmost point in order to visit *ALL* of the 'N' houses
// (i.e. if we start at 'a'/'b' and end at 'b'/'a'); if 'a' and 'b' **ARE** the minimum and maximum
// values of the given numbers, then we **ALWAYS DO NOT** go through the northmost point in order to
// visit *ALL* of the 'N' houses (i.e. if we start at 'a'/'b' and end at 'b'/'a') (which is why we do
// 'K - nrs[N - 1] + nrs[0]' and *NOT* 'nrs[N - 1] + nrs[0]' in our program).
