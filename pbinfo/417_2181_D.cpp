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
const int M = 1e6 + 3;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int N;
    cin >> N;

    int cur_res = 0;
    for (LL cur_N = 2, cur_fact = 1; cur_N <= N; ++cur_N)
    {
        cur_res = ((cur_N * cur_res) % M + (cur_fact * (cur_N * cur_N - (cur_N * (cur_N + 1)) / 2) % M)) % M;
        cur_fact = (cur_fact * cur_N) % M;
    }

    cout << cur_res;
}
