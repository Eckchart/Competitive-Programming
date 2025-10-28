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
typedef long long ll;
typedef pair<int, int> pii;


int main()
{
    ifstream cin("orar.in");
    ofstream cout("orar.out");

    int N;
    cin >> N;

    vector<int> nrs(N + 1);
    for (int i = 1; i <= N; ++i)
    {
        cin >> nrs[i];
    }
    sort(begin(nrs) + 1, end(nrs), greater<int>());

    int Q;
    cin >> Q;

    vector<int> mars_occ(N + 2);
    while (Q--)
    {
        int x, y;
        cin >> x >> y;

        ++mars_occ[x];
        --mars_occ[y + 1];
    }
    partial_sum(begin(mars_occ), end(mars_occ), begin(mars_occ));
    sort(begin(mars_occ) + 1, end(mars_occ), greater<int>());

    ll max_sum = 0;
    for (int cur_idx = 1; cur_idx <= N; ++cur_idx)
    {
        max_sum += (ll)mars_occ[cur_idx] * nrs[cur_idx];
    }

    cout << max_sum;
}
