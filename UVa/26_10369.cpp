#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <cmath>
using namespace std;
using pii = pair<int, int>;
vector<int> parent, tree_size;
vector<pair<double, pii>> adj;


void make_set(const int &vertex)
{
    parent[vertex] = vertex;
    tree_size[vertex] = 1;
}


int find_leader(const int &vertex)
{
    if (vertex == parent[vertex])
    {
        return vertex;
    }
    return parent[vertex] = find_leader(parent[vertex]);
}


void unite_sets(int &node1, int &node2)
{
    node1 = find_leader(node1);
    node2 = find_leader(node2);
    
    if (node1 != node2)
    {
        if (tree_size[node1] < tree_size[node2])
        {
            swap(node1, node2);
        }

        parent[node2] = node1;
        tree_size[node1] += tree_size[node2];
    }
}


inline double dist(const pii &town1, const pii &town2)
{
    auto sq = [](const int &a) -> int
    {
        return a * a;
    };

    return sqrt(sq(town2.first - town1.first) + sq(town2.second - town1.second));
}


void Kruskal(const int &P, int &S)
{
    for (int node = 1; node <= P; ++node)
    {
        make_set(node);
    }

    sort(begin(adj), end(adj));

    vector<pair<double, pii>> res_edges;
    for (const auto &edge : adj)
    {
        int CC1 = edge.second.first, CC2 = edge.second.second;

        if (find_leader(CC1) != find_leader(CC2))
        {
            res_edges.push_back({edge.first, {CC1, CC2}});
            unite_sets(CC1, CC2);
        }
    }

    sort(begin(res_edges), end(res_edges), greater<pair<double, pii>>());

    // Well, of course 'S' eliminates the highest S - 1 edges, since it's like if we chose a spanning *tree*
    // *of the MST* having exactly 'S' nodes and the maximum total cost that one can obtain out of a spanning
    // tree of the MST (i.e. the sum of the weights of its edges is maximum for a spanning tree of the MST having
    // exactly 'S' nodes); since it's a tree its number of edges will be one less than its number of nodes, those
    // edges of the spanning tree representing the edges that we have eliminated with 'S'; but, since with 'S' we
    // don't actually choose the edges we eliminate, but the vertices, it results that we'll eliminate S - 1 edges
    // (i.e. the number of edges of the resulting spanning tree of the MST, with the properties described above),
    // and thus that our answer will be the 'S'th edge (we display 'S - 1' because we index from 0 here).
    cout << setprecision(2) << fixed << res_edges[S - 1].first << "\n";
}


int main()
{
    cin.sync_with_stdio(0);

    int N;
    cin >> N;

    while (N--)
    {
        int S, P;
        cin >> S >> P;
        parent.resize(P);
        tree_size.resize(P);
        vector<pii> coords;

        for (int i = 0; i < P; ++i)
        {
            int x, y;
            cin >> x >> y;

            coords.push_back({x, y});
        }

        for (int i = 0; i < P; ++i)
        {
            for (int j = i + 1; j < P; ++j)
            {
                adj.push_back({dist(coords[i], coords[j]), {i, j}});
            }
        }

        Kruskal(P, S);

        adj.clear();
    }
}
