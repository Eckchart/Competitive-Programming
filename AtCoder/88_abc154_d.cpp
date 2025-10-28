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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.precision(6);
    cout.flags(ios::fixed);

    int N, K;
    cin >> N >> K;

    vector<int> nrs(N);
    for (int &nr : nrs)
    {
        cin >> nr;
    }

    int max_sum = accumulate(begin(nrs), begin(nrs) + K, 0), cur_sum = max_sum;
    for (int i = K; i < N; ++i)
    {
        max_sum = max(max_sum, cur_sum += nrs[i] - nrs[i - K]);
    }

    cout << (1.0 / 2) * max_sum + (K / 2.0);
}
