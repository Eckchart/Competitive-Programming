#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_NR_NODES = 1e4;
pi max2_weights;
vector<vector<pi>> adj;
bitset<MAX_NR_NODES + 1> was_visited;


void dfs(const int vertex, const int cur_weight = 0)
{
    was_visited[vertex] = 1;
    if (cur_weight > max2_weights.first)
    {
        max2_weights = {cur_weight, vertex};
    }

    for (const auto &adj_node : adj[vertex])
    {
        if (!was_visited[adj_node.first])
        {
            dfs(adj_node.first, cur_weight + adj_node.second);
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string cur_line;
    bool first{true};
    int beg_node;
    while (getline(cin, cur_line))
    {
        if (cur_line.empty())
        {
            // It works without including this case (of a blank line,
            // i.e. of a graph with 0 nodes), as well.
            if (first)
            {
                cout << "0\n";
                continue;
            }
            dfs(beg_node);  // probably works without using the 'beg_node' thing, as well.
            was_visited.reset();
            dfs(max2_weights.second);

            cout << max2_weights.first << "\n";

            max2_weights = {0, 0};
            was_visited.reset();
            adj.clear();
            first = true;
            continue;
        }

        istringstream line_str(cur_line);
        int x, y, c;
        line_str >> x >> y >> c;

        beg_node = x;
        if (first)
        {
            adj.resize(MAX_NR_NODES + 1);
            first = false;
        }
        adj[x].push_back({y, c});
        adj[y].push_back({x, c});
    }
    // It works without including this case (of a blank line,
    // i.e. of a graph with 0 nodes), as well.
    if (first)
    {
        cout << "0\n";
    }
    else
    {
        dfs(beg_node);
        was_visited.reset();
        dfs(max2_weights.second);

        // Obviously, for UVa, without the newline at the end,
        // you just get WA ;d
        cout << max2_weights.first << "\n";
    }
}
