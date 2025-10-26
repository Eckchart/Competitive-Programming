#include <iostream>
#include <algorithm>
#include <queue>
#include <vector>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    short n, m;
    cin >> n >> m;

    vector<short> degree(n + 1);
    vector<vector<short>> adj(n + 1);
    while (m--)
    {
        short i, j;
        cin >> i >> j;

        adj[i].emplace_back(j);
        adj[j].emplace_back(i);
        ++degree[i], ++degree[j];
    }

    // Second thing is basically that node's group number.
    queue<pair<short, short>> deg0_nodes;
    for (short node = 1; node <= n; ++node)
    {
        if (degree[node] == 1)
        {
            deg0_nodes.push({node, 1});
        }
    }

    short nr_groups = 0;
    while (!deg0_nodes.empty())
    {
        const auto cur_node = deg0_nodes.front();
        deg0_nodes.pop();

        // Node has to have adjacent nodes to be taken as a group;
        // specifically, we could get a node which would have degree 0
        // if we removed all of its adjacent nodes, which we could do if
        // its adjacent nodes had degree 1; on the second last node, its
        // degree will become 1 and so then we'll, quite erroneously, place it
        // in the queue; we can fix this easily by checking that any node in
        // the queue actually has degree 1, either by doing the max update
        // in the for itself, or just with a if (like this), etc.
        if (degree[cur_node.first] == 1)
        {
            nr_groups = max(nr_groups, cur_node.second);
        }

        for (const short &adj_node : adj[cur_node.first])
        {
            if (--degree[adj_node] == 1)
            {
                deg0_nodes.push({adj_node, cur_node.second + 1});
            }
        }
    }

    cout << nr_groups;
}
