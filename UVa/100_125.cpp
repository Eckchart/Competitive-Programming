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
const int MAX_NR_NODES = 1e3;  // this is just a guess ig
int nr_nodes;


void set_nr_paths(vector<vector<int>> &nr_paths)
{
    for (int k = 0; k < nr_nodes; ++k)
    {
        for (int i = 0; i < nr_nodes; ++i)
        {
            for (int j = 0; j < nr_nodes; ++j)
            {
                nr_paths[i][j] += nr_paths[i][k] * nr_paths[k][j];
            }
        }
    }
}


bool is_positive_circuit(const int start, const int end, const vector<vector<int>> &nr_paths)
{
    for (int inter_node = 0; inter_node < nr_nodes; ++inter_node)
    {
        if (nr_paths[inter_node][inter_node] && nr_paths[start][inter_node] && nr_paths[inter_node][end])
        {
            return true;
        }
    }
    return false;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    for (int CITY_NR = 0, nr_edges; cin >> nr_edges; ++CITY_NR, nr_nodes = 0)
    {
        vector<vector<int>> nr_paths(MAX_NR_NODES, vector<int>(MAX_NR_NODES));

        for (int i = 0; i < nr_edges; ++i)
        {
            int x, y;
            cin >> x >> y;

            nr_paths[x][y] = 1;
            nr_nodes = max({nr_nodes, x, y});
        }
        ++nr_nodes;

        set_nr_paths(nr_paths);

        cout << "matrix for city " << CITY_NR << "\n";
        for (int node1 = 0; node1 < nr_nodes; ++node1)
        {
            for (int node2 = 0; node2 < nr_nodes; ++node2)
            {
                cout << (is_positive_circuit(node1, node2, nr_paths) ? -1 : nr_paths[node1][node2]) << " \n"[node2 == nr_nodes - 1];
            }
        }
    }
}
