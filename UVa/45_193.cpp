#include <iostream>
#include <bitset>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int &MAX_NODES = 100;
vector<vector<int>> adj;
vector<int> cur_coloring, res_coloring;
int cur_max_black = 0;
bitset<MAX_NODES + 1> is_black;
int n, m, nr_vis;


bool can_color_black(const int &node)
{
    for (const int &adj_node : adj[node])
    {
        // Loops aren't given in the UVA testcases, so we needn't
        // handle them (which is trivial anyway), like some sources
        // do.
        if (is_black[adj_node])
        {
            return false;
        }
    }
    return true;
}


void solve(const int &node, const int &cur_nr_black)
{
    if (cur_nr_black > cur_max_black)
    {
        cur_max_black = cur_nr_black;

        // Simply doing 'res_coloring = cur_coloring' does *not* work.
        res_coloring.clear();
        for (const int &node : cur_coloring)
        {
            res_coloring.emplace_back(node);
        }
    }
    
    // If we have no more nodes to visit.
    // Second condition is pruning; notice how it's not
    // 'cur_nr_black + n - node <= cur_max_black', which means that
    // if we are at this point, at node 'node', we haven't actually
    // "processed" 'node', we've processsed every node *before* it,
    // but not itself as well!
    if (node == n + 1 || cur_nr_black + n + 1 - node <= cur_max_black)
    {
        return;
    }

    for (int cand_black_node = node; cand_black_node <= n; ++cand_black_node)
    {
        if (can_color_black(cand_black_node))
        {
            is_black[cand_black_node] = true;
            cur_coloring.emplace_back(cand_black_node);

            solve(cand_black_node + 1, cur_nr_black + 1);

            is_black[cand_black_node] = false;
            cur_coloring.pop_back();
        }
    }
}


int main()
{
    cin.sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        cin >> n >> m;
        adj.resize(n + 1);

        while (m--)
        {
            int x, y;
            cin >> x >> y;

            adj[x].emplace_back(y);
            adj[y].emplace_back(x);
        }

        solve(1, 0);

        cout << cur_max_black << "\n";
        while (cur_max_black != 1)
        {
            cout << res_coloring.back() << " ";
            res_coloring.pop_back();
            --cur_max_black;
        }
        // (From UVA) "The second line should contain [...] the list of black
        // nodes, **separated** by a blank".
        cout << res_coloring[--cur_max_black] << "\n";
        res_coloring.pop_back();
        
        adj.clear();
    }
}
