#include <iostream>
#include <bitset>
#include <vector>
using namespace std;
vector<vector<pair<int, int>>> adj(101);
bitset<101> node_is_visited, color_is_visited[101];
int res_nr_colors;
bool EXIT;


void dfs(const int &cur_vertex, const int &end_vertex, const int &color, const int &q)
{
    node_is_visited[cur_vertex] = 1;

    for (const auto &adj_node : adj[cur_vertex])
    {
        if (EXIT)
        {
            return;
        }
        
        if (!node_is_visited[adj_node.first] && adj_node.second == color)
        {
            if (adj_node.first == end_vertex)
            {
                ++res_nr_colors;
                // Gotta do this "EXIT" thing in order to actually *completely*
                // exit out of this function, *without doing **anything else***,
                // if we entered this block.
                EXIT = true;
                return;
            }
            dfs(adj_node.first, end_vertex, color, q);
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
        int i, j, color;
        cin >> i >> j >> color;

        adj[i].push_back({j, color});
        adj[j].push_back({i, color});
    }

    int q;
    cin >> q;

    while (q--)
    {
        int beg_node, end_node;
        cin >> beg_node >> end_node;
        for (const auto &adj_node : adj[beg_node])
        {
            if (!color_is_visited[adj_node.second][q])
            {
                color_is_visited[adj_node.second][q] = 1;
                dfs(beg_node, end_node, adj_node.second, q);

                node_is_visited.reset();
                EXIT = false;
            }
        }

        cout << res_nr_colors << "\n";
        res_nr_colors = 0;
    }
}