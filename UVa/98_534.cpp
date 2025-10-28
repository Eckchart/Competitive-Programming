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
const double INF{1e9};


double get_dist(const pii &stone1, const pii &stone2)
{
    return sqrt((stone1.first - stone2.first) * (stone1.first - stone2.first)
               + (stone1.second - stone2.second) * (stone1.second - stone2.second));
}


double get_minimax(const int nr_stones, vector<vector<double>> &dist, const int idx_start = 0, const int idx_end = 1)
{
    for (int k = 0; k < nr_stones; ++k)
    {
        for (int i = 0; i < nr_stones; ++i)
        {
            for (int j = 0; j < nr_stones; ++j)
            {
                dist[i][j] = min(dist[i][j], max(dist[i][k], dist[k][j]));
            }
        }
    }

    return dist[idx_start][idx_end];
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.precision(3);
    cout.flags(ios::fixed);

    int n;
    for (int SCENARIO_NR = 1; cin >> n, n; ++SCENARIO_NR)
    {
        vector<pii> coords(n);
        for (pii &coord : coords)
        {
            cin >> coord.first >> coord.second;
        }

        vector<vector<double>> dist(n, vector<double>(n));
        for (int i = 0; i < n; ++i)
        {
            for (int j = i + 1; j < n; ++j)
            {
                dist[i][j] = dist[j][i] = get_dist(coords[i], coords[j]);
            }
        }

        cout << "Scenario #" << SCENARIO_NR << "\n" << "Frog Distance = " << get_minimax(n, dist) << "\n\n";
    }
}
