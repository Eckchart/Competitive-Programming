#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
using pii = pair<int, int>;
vector<pii> towns = {{0, 0}};
vector<pair<int, pii>> adj;
vector<int> parent, tree_size;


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


void unite_sets(int node1, int node2)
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


inline int dist(const pii &town1, const pii &town2)
{
    auto sq = [](const int a) -> int
    {
        return a * a;
    };

    // So yeah, we actually don't need the square root and thus won't get into
    // the hassle of dealing with doubles!
    return sq(town2.first - town1.first) + sq(town2.second - town1.second);
}


void Kruskal()
{
    sort(begin(adj), end(adj));
    for (const auto &edge : adj)
    {
        int CC1 = edge.second.first, CC2 = edge.second.second;

        if (find_leader(CC1) != find_leader(CC2))
        {
            cout << CC1 << " " << CC2 << "\n";
            unite_sets(CC1, CC2);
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
        int N;
        cin >> N;
        parent.resize(N + 1);
        tree_size.resize(N + 1);

        for (int i = 0; i < N; ++i)
        {
            int x, y;
            cin >> x >> y;

            towns.push_back({x, y});
        }

        int M;
        cin >> M;
        // Make all towns/nodes isolated (we need to do it now).
        for (int town = 1; town <= N; ++town)
        {
            make_set(town);
        }

        for (int i = 0; i < M; ++i)
        {
            int town1, town2;
            cin >> town1 >> town2;

            unite_sets(town1, town2);
        }

        bool is_already_connected = true;
        int cand_total_leader = find_leader(1);
        for (int town = 2; town <= N && is_already_connected; ++town)
        {
            if (find_leader(town) != cand_total_leader)
            {
                is_already_connected = false;
            }
        }

        if (is_already_connected)
        {
            cout << "No new highways need" << "\n";
            towns = {{0, 0}};
            adj.clear();

            if (t)
            {
                cout << "\n";
            }
            continue;
        }

        for (int i = 1; i <= N; ++i)
        {
            for (int j = i + 1; j <= N; ++j)
            {
                adj.push_back({dist(towns[i], towns[j]), {i, j}});
                adj.push_back({dist(towns[i], towns[j]), {j, i}});
            }
        }

        Kruskal();

        // We should not print a blank line after the last test case (however,
        // it *is* fine that we print a '\n' character after the last edge of
        // the last test, observe how that doesn't mean we print a newline, it's
        // just that at the end we'll have an extra line which contains nothing,
        // which signifies the end of the very last line of all the tests).
        if (t)
        {
            cout << "\n";
        }

        towns = {{0, 0}};
        adj.clear();
    }
}
