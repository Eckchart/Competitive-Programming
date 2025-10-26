#include <iostream>
#include <bitset>
#include <vector>
using namespace std;
using LL = long long;
const int MAX_NR_NODES = 15e4;
vector<vector<int>> adj(MAX_NR_NODES + 1);
bitset<MAX_NR_NODES + 1> is_visited;
LL cur_CC_nodes, cur_CC_edges;


void dfs(const int &node)
{
    ++cur_CC_nodes;
    is_visited[node] = true;

    for (const int &adj_node : adj[node])
    {
        ++cur_CC_edges;

        if (!is_visited[adj_node])
        {
            dfs(adj_node);
        }
    }
}


int main()
{
    cin.sync_with_stdio(0);
    
    int n, m;
    cin >> n >> m;

    while (m--)
    {
        int i, j;
        cin >> i >> j;
        
        adj[i].emplace_back(j);
        adj[j].emplace_back(i);
    }

    for (int node = 1; node <= n; ++node)
    {
        if (!is_visited[node])
        {
            dfs(node);

            // Checking '(cur_CC_nodes * (cur_CC_nodes - 1)) != cur_CC_edges' is the same as checking
            // '(cur_CC_nodes * (cur_CC_nodes - 1)) / 2 != cur_CC_edges / 2'; the reason the '/ 2' appears
            // for 'cur_CC_edges' is because if we visited edge [x, y], and we mark that as
            // visited, then we will *still* visit edge [y, x], not having it marked as visited
            // earlier; thus, we will count that edge twice; it is not hard to see that this means
            // we will count every edge in the current connected component twice.
            if ((cur_CC_nodes * (cur_CC_nodes - 1)) != cur_CC_edges)
            {
                cout << "NO";
                return 0;
            }

            cur_CC_nodes = cur_CC_edges = 0;
        }
    }

    cout << "YES";
}


// Key observation: every connected component must be a complete graph (in order for
// the given condition to hold).
