#include <iostream>
#include <cassert>
#include <bitset>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_NODES = 1e5;
bitset<MAX_NODES + 1> has_cat, is_visited;
vector<vector<int>> adj;
int n, m;
int res = 0;
bool is_good = true;


void dfs(const int &node, int nr_consec_cats)
{
    is_visited[node] = true;

    if (has_cat[node])
    {
        ++nr_consec_cats;
    }
    else
    {
        nr_consec_cats = 0;
    }
    if (nr_consec_cats > m)
    {
        return;
    }

    bool found_non_vis_adj_node = false;
    for (const int &adj_node : adj[node])
    {
        if (!is_visited[adj_node])
        {
            found_non_vis_adj_node = true;
            dfs(adj_node, nr_consec_cats);
        }
    }

    // If we enter this, it means current node ('node') is a *leaf*, and it
    // also means that the path to this leaf/node is a good path (doesn't contain
    // more than 'm' consecutive cats), since otherwise we would have "abandoned" it
    // and never got to this point (which makes sense, because why should we continue
    // down the same path if we found out (while traversing it, and not being finished
    // with it) it's not good?).
    if (!found_non_vis_adj_node)
    {
        res += is_good;
        is_good = true;
    }
}


int main()
{
    cin.sync_with_stdio(0);

    cin >> n >> m;
    
    adj.resize(n + 1);
    for (int node = 1; node <= n; ++node)
    {
        bool is_cat_vertex;
        cin >> is_cat_vertex;

        has_cat[node] = is_cat_vertex;
    }

    for (int i = 1; i < n; ++i)    
    {
        int x, y;
        cin >> x >> y;

        adj[x].emplace_back(y);
        adj[y].emplace_back(x);
    }

    dfs(1, 0);

    cout << res;
}
