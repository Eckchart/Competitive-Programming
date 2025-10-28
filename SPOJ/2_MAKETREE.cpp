#include <iostream>
#include <vector>
using namespace std;
vector<vector<int>> adj;
vector<int> inv_top_sorted_elems, parent;
vector<bool> is_visited;


void DFS(const int vertex)
{
    is_visited[vertex] = 1;
    for (int adj_vertex : adj[vertex])
    {
        if (!is_visited[adj_vertex])
        {
            DFS(adj_vertex);
        }
    }
    inv_top_sorted_elems.emplace_back(vertex);
}


void top_sort(const int N)
{
    for (int vertex = 1; vertex <= N; ++vertex)
    {
        if (!is_visited[vertex])
        {
            DFS(vertex);
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, K;
    cin >> N >> K;
    adj.resize(N + 1);
    is_visited.resize(N + 1);
    parent.resize(N + 1);

    for (int ascendant = 1; ascendant <= K; ++ascendant)
    {
        short W;
        cin >> W;
        
        while (W--)
        {
            int descendant;
            cin >> descendant;
            adj[ascendant].emplace_back(descendant);
        }
    }

    top_sort(N);

    for (int i = 0; i < N - 1; ++i)
    {
        parent[inv_top_sorted_elems[i]] = inv_top_sorted_elems[i + 1];
    }

    for (int i = 1; i <= N; ++i)
    {
        cout << parent[i] << "\n";
    }
}


// Note: The resulting graph (which can be built via the parent of each
// node, at the end) is always a 1-ary tree, i.e. each node always has
// only one child (except the graph's (only) leaf, obviously).
