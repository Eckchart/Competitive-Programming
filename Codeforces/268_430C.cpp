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
const int MAX_N = 1e5;
vector<vector<int>> adj;
bitset<2> is_changed;
vector<int> init, goal, changed_nodes;


void dfs(const int node, const int mod2_depth)
{
    static bitset<MAX_N + 1> was_visited;

    was_visited[node] = true;
    bool was_changed = false;
    if ((init[node] ^ is_changed[mod2_depth]) != goal[node])
    {
        is_changed.flip(mod2_depth);
        changed_nodes.emplace_back(node);
        was_changed = true;
    }
    
    for (const int &adj_node : adj[node])
    {
        if (!was_visited[adj_node])
        {
            dfs(adj_node, mod2_depth ^ 1);
        }
    }

    if (was_changed)
    {
        is_changed.flip(mod2_depth);
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;

    adj.resize(n + 1);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;

        adj[x].emplace_back(y);
        adj[y].emplace_back(x);
    }
    init.resize(n + 1), goal.resize(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> init[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        cin >> goal[i];
    }

    dfs(1, 0);

    cout << changed_nodes.size() << "\n";
    for (const int &changed_node : changed_nodes)
    {
        cout << changed_node << "\n";
    }
}
