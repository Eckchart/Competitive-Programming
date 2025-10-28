#include <iostream>
#include <queue>
#include <vector>
#include <bitset>
using namespace std;
bitset<501> is_visited;


int asap_Kahn(const short &query_node, const vector<vector<short>> &rev_adj, const vector<short> &weights)
{
    queue<short> in0_nodes;
    in0_nodes.emplace(query_node);
    int cur_sum = 0;

    while (!in0_nodes.empty())
    {
    dequeue:
        const short node = in0_nodes.front();
        in0_nodes.pop();

        for (const auto &adj_vertex : rev_adj[node])
        {
            // Consider the following example (just listing the edge connections *NON-REVERSED*):
            /* 12 4
             * 1 4
             * 1 12
             */
            // If you do the algorithm and stuff, you'll see that you'll count 1 twice, thus it seems
            // that you should have a map to make sure you haven't visited a node twice; I reckon we
            // don't need it for the other function finding the maximum position since we're working
            // just fine with the interior degrees of each node, kind of like in the classical algorithm.
            if (!is_visited[adj_vertex])
            {
                cur_sum += weights[adj_vertex];
                in0_nodes.emplace(adj_vertex);
                is_visited[adj_vertex] = 1;
            }
        }
    }

    return cur_sum;
}


// `As last as possible`.
int alap_Kahn(const short &query_node, const vector<vector<short>> &adj, const short &nr_nodes,
              vector<short> in_degree, const vector<short> &weights)
{
    queue<short> in0_nodes;
    int cur_sum = 0;
enqueue:
    for (short node = 1; node <= nr_nodes; ++node)
    {
        if (node != query_node && in_degree[node] == 0)
        {
            in0_nodes.emplace(node);
            cur_sum += weights[node];
        }
    }

    while (!in0_nodes.empty())
    {
    dequeue:
        const short node = in0_nodes.front();
        in0_nodes.pop();

        for (const auto &adj_vertex : adj[node])
        {
            if (adj_vertex != query_node && --in_degree[adj_vertex] == 0)
            {
                cur_sum += weights[adj_vertex];
                in0_nodes.emplace(adj_vertex);
            }
        }
    }

    return cur_sum;
}


int main()
{
    short v, e;
    int case_nr = 0;
    while (cin >> v >> e && v)
    {
        cout << "Case #" << ++case_nr << ":\n";

        vector<vector<short>> rev_adj(v + 1), adj(v + 1);
        vector<short> in_degree(v + 1), weights(v + 1);

        for (short i = 1; i <= v; ++i)
        {
            cin >> weights[i];
        }
        
        while (e--)
        {
            short i, j;
            cin >> i >> j;

            rev_adj[j].push_back(i);
            adj[i].push_back(j);
            ++in_degree[j];
        }

        int q;
        cin >> q;
        while (q--)
        {
            short query_node;
            cin >> query_node;
            cout << alap_Kahn(query_node, adj, v, in_degree, weights)
                    - asap_Kahn(query_node, rev_adj, weights) << "\n";
            is_visited.reset();
        }
        
        cout << "\n";
    }
}
