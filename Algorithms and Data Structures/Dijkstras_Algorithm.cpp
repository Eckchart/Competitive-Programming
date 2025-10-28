/* =======================================================================
 * DIJKSTRA ON SPARSE GRAPHS USING PRIORITY_QUEUE:
 * COMPLEXITY: O((n + m) * log(m)) (if using std::priority_queue) OR
 * O((n + m) * log(n)) (if using std::set), n - nr. nodes, m - nr. edges.
 * From the complexity, if the number of edges (m) is of the order O(n^2),
 * then this algorithm is suboptimal, because then the complexity would be
 * O(n^2 * log(m)) (or O(n^2 * log(n)), if implemented with std::set),
 * when we could actually implement an algorithm of complexity
 * O(n^2 + m) (= O(2 * n^2) = O(n^2)).
 * =======================================================================
 */


#include <iostream>
#include <cmath>
#include <queue>
#include <vector>
#include <stack>
using namespace std;
using pii = pair<int, int>;
const int INF = 0x3f3f3f3f;
// Adjacency list holding an array with elements of type pair<>.
// element.first is the actual vertex, adjacent to some other (currently
// chosen) vertex x;
// element.second is the cost/weight of going to the adjacent vertex, from some
// (currently chosen) vertex x.
vector<vector<pii>> adj_vertices;
vector<int> cur_shortest_dist, predecessor;
// Second element in the pair is the node;
// First element in the pair is the distance (weight) from *start_node* to 'node'
// (i.e. to the second element in the pair / current node).
priority_queue<pii, vector<pii>, greater<pii>> unmarked_nodes;
int nr_nodes, nr_edges, start_node;


void Dijkstra_SPARSE_HEAPS(const int start_node)
{
    cur_shortest_dist.assign(nr_nodes + 1, INF);
    cur_shortest_dist[start_node] = 0;
    predecessor.assign(nr_nodes + 1, -1);
    unmarked_nodes.push({0, start_node});

    while (!unmarked_nodes.empty())
    {
        const int cur_vertex = unmarked_nodes.top().second;
        // Distance from 'start_node' to 'cur_vertex'.
        const int dist_from_start_node = unmarked_nodes.top().first;
        unmarked_nodes.pop();

        if (dist_from_start_node != cur_shortest_dist[cur_vertex])
        {
            continue;
        }

        // Other possible name for '_adj_vertex': 'raw_adj_vertex'.
        // Or something like 'adj_vertex_properties/attributes', idk.
        for (const auto &_adj_vertex : adj_vertices[cur_vertex])
        {
            const int adj_vertex = _adj_vertex.first;
            const int weight = _adj_vertex.second;

            if (dist_from_start_node + weight < cur_shortest_dist[adj_vertex])
            {
                cur_shortest_dist[adj_vertex] = dist_from_start_node + weight;
                predecessor[adj_vertex] = cur_vertex;
                unmarked_nodes.push({cur_shortest_dist[adj_vertex], adj_vertex});
            }
        }
    }
}


/* ================================================================================
 * DIJKSTRA ON DENSE GRAPHS; COMPLEXITY: O(n^2 + m) (n - nr. nodes, m - nr. edges).
 * ================================================================================
 */


// Note: The algorithm below for restoring the shortest path from the 'start_node' to any other
// node works perfectly fine with this implementation of Dijkstra's algorithm, as well.
void Dijkstra_DENSE(const int start_node)
{
    const int INF = 0x3f3f3f3f;
    vector<vector<pii>> adj;
    vector<bool> was_marked(nr_nodes + 1);
    vector<int> cur_shortest_dist(nr_nodes + 1, INF), predecessor(nr_nodes + 1, -1);

    cur_shortest_dist[start_node] = 0;

    // We will have 'nr_nodes' iterations, and at every iteration we select an unmarked vertex 'v',
    // such that 'cur_shortest_dist[v]' is minimum, among all the other currently-unmarked vertices.
    for (int i = 0; i < nr_nodes; ++i)
    {
        // Get minimum currently-unmarked vertex.
        int min_vertex = -1;
        for (int cur_node = 1; cur_node <= nr_nodes; ++cur_node)
        {
            if (!was_marked[cur_node] && (min_vertex == -1 || cur_shortest_dist[cur_node] < cur_shortest_dist[min_vertex]))
            {
                min_vertex = cur_node;
            }
        }

        // If 'cur_shortest_dist[min_vertex] = INF', then this basically means that the only vertices remaining
        // (i.e., the only vertices unmarked) are those that we cannot reach from 'start_node' (i.e. there is
        // *NO* path from 'start_node' to any of those vertices), and so there would be absolutely no reason to
        // continue past this point.
        if (cur_shortest_dist[min_vertex] == INF)
        {
            break;
        }

        was_marked[min_vertex] = true;
        for (const auto &edge : adj[min_vertex])
        {
            const int adj_node = edge.first, weight = edge.second;

            if (cur_shortest_dist[min_vertex] + weight < cur_shortest_dist[adj_node])
            {
                cur_shortest_dist[adj_node] = cur_shortest_dist[min_vertex] + weight;
                predecessor[adj_node] = min_vertex;
            }
        }
    }
}


// RESTORING THE PATH FROM NODE 'start_node' (the exact one chosen in the
// Dijkstra algorithm itself) TO ANY POSSIBLE NODE 'end_node'.
stack<int> restored_path(const int end_node)
{
    stack<int> path;
    for (int vertex = end_node; vertex != -1; vertex = predecessor[vertex])
    {
        path.emplace(vertex);
    }

    return path;
}
