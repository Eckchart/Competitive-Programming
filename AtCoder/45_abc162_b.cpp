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

    LL N;
    cin >> N;

    LL ans = (N * (N + 1)) / 2;
    ans -= 3LL * ((N / 3) * (N / 3 + 1)) / 2;
    ans -= 5LL * ((N / 5) * (N / 5 + 1)) / 2;
    ans += 15LL * ((N / 15) * (N / 15 + 1)) / 2;


    cout << ans;
}
