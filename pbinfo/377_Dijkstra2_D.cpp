#include <fstream>
#include <queue>
#include <vector>
using namespace std;
const int INF = 0x3f3f3f3f;
vector<vector<pair<int, int>>> adj;
vector<int> shortest_dist;
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> unmarked_nodes;
int nr_nodes, nr2_edges, start_node;


void Dijkstra(const int &start_node)
{
    unmarked_nodes.push({0, start_node});
    shortest_dist[start_node] = 0;

    while (!unmarked_nodes.empty())
    {
        const int cur_vertex = unmarked_nodes.top().second;
        const int dist_from_start_node = unmarked_nodes.top().first;
        unmarked_nodes.pop();

        if (dist_from_start_node != shortest_dist[cur_vertex])
        {
            continue;
        }

        for (const auto &_adj_vertex : adj[cur_vertex])
        {
            const int adj_vertex = _adj_vertex.first;
            const int weight = _adj_vertex.second;
            if (shortest_dist[cur_vertex] + weight < shortest_dist[adj_vertex])
            {
                shortest_dist[adj_vertex] = shortest_dist[cur_vertex] + weight;
                unmarked_nodes.push({shortest_dist[adj_vertex], adj_vertex});
            }
        }
    }
}


int main()
{
    ifstream fin("dijkstra2.in");

    fin >> nr_nodes >> nr2_edges >> start_node;
    adj.resize(nr_nodes + 1);
    shortest_dist.resize(nr_nodes + 1, INF);
    
    while (nr2_edges--)
    {
        int i, j, weight;
        fin >> i >> j >> weight;

        adj[i].push_back({j, weight});
        adj[j].push_back({i, weight});
    }

    Dijkstra(start_node);

    ofstream fout("dijkstra2.out");
    for (int node = 1; node <= nr_nodes; ++node)
    {
        fout << (shortest_dist[node] == INF ? -1 : shortest_dist[node]) << " ";
    }
}


// ID: #1887.