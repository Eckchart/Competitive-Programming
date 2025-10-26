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
    int pow4n;
    scanf("%d", &pow4n);
    // The elements of this vector seem to need to be of long long type in order for the
    // 'partial_sum' function to work correctly.
    vector<LL> nrs(pow4n);
    for (LL &nr : nrs)
    {
        scanf("%I64d", &nr);
    }
    sort(begin(nrs), end(nrs), greater<int>());

    vector<LL> pref(pow4n);
    partial_sum(begin(nrs), end(nrs), begin(pref));
    LL res = 0;
    for (int nr_to_add = 1; nr_to_add <= pow4n; nr_to_add *= 4)
    {
        res += pref[nr_to_add - 1];
    }

    printf("%I64d", res);
}
