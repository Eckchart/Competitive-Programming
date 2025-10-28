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

    int N, K;
    cin >> N >> K;

    vector<vector<int>> T(N + 1, vector<int>(N + 1));
    for (int i = 1; i <= N; ++i)
    {
        for (int j = 1; j <= N; ++j)
        {
            cin >> T[i][j];
        }
    }

    vector<int> cur_perm(N - 1);
    iota(begin(cur_perm), end(cur_perm), 2);

    int res = 0;
    do
    {
        int weight_this_perm = T[1][cur_perm.front()] + T[cur_perm.back()][1];
        for (int i = 1; i < N - 1; ++i)
        {
            weight_this_perm += T[cur_perm[i]][cur_perm[i - 1]];
        }
        res += weight_this_perm == K;
    } while (next_permutation(begin(cur_perm), end(cur_perm)));

    cout << res;
}
