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
const int M = 2019;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string S;
    cin >> S;

    vector<int> cnt(M);
    cnt[0] = 1;
    int cur_pow10 = 1, suff_rem = 0;
    LL ans = 0;
    for (int i = S.size() - 1; ~i; --i)
    {
        suff_rem = ((S[i] - '0') * cur_pow10 + suff_rem) % M;
        cur_pow10 = (cur_pow10 * 10) % M;
        ans += cnt[suff_rem]++;
    }

    cout << ans;
}
