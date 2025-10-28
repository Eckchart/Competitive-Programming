#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("ninjago.in");
ofstream cout("ninjago.out");
#endif
#define cin ::cin
#define cout ::cout
const int NR_OBSTACLES = 4;
int nr_good;
vector<bool> was_vis;
vector<int> tree_depth, parent;


struct Corridor
{
    int node1, node2, nr_Es, str_cost;
    Corridor(const int _node1, const int _node2, const int _nr_Es, const int _str_cost) : node1{_node1}, node2{_node2}, nr_Es{_nr_Es}, str_cost{_str_cost} {}
    inline bool operator<(const Corridor &other)
    {
        if (this->nr_Es == other.nr_Es)
        {
            return this->str_cost < other.str_cost;
        }
        return this->nr_Es < other.nr_Es;
    }
};
vector<vector<Corridor>> adj;
vector<Corridor> edges;


void dfs(const int cnode)
{
    was_vis[cnode] = true;
    ++nr_good;
    for (const auto &anode : adj[cnode])
    {
        if (!was_vis[anode.node2] && anode.nr_Es == 0)
        {
            dfs(anode.node2);
        }
    }
}


inline int get_cost1_str(const string &str)
{
    return count(begin(str), end(str), 'E');
}


int get_cost2_str(const string &str)
{
    int ans{};
    for (int i = 0, pow5{1}; i < NR_OBSTACLES; ++i, pow5 *= 5)
    {
        if (str[i] == 'E')
        {
            continue;
        }
        ans += (str[i] - 'A' + 1) * pow5;
    }
    return ans;
}


int find_rep(const int node)
{
    if (node == parent[node])
    {
        return node;
    }
    return parent[node] = find_rep(parent[node]);
}


void merge(int node1, int node2)
{
    node1 = find_rep(node1);
    node2 = find_rep(node2);
    if (node1 ^ node2)
    {
        if (tree_depth[node1] < tree_depth[node2])
        {
            swap(node1, node2);
        }
        if (tree_depth[node1] == tree_depth[node2])
        {
            ++tree_depth[node1];
        }
        parent[node2] = node1;
    }
}


array<int, 3> Kruskal()
{
    sort(begin(edges), end(edges));
    int nr_help_cors{}, nr_Es{}, ener_spent{};
    for (const auto &edge : edges)
    {
        const int node1 = find_rep(edge.node1);
        const int node2 = find_rep(edge.node2);
        if (node1 != node2)
        {
            merge(node1, node2);
            nr_help_cors += !!edge.nr_Es;
            nr_Es += edge.nr_Es;
            ener_spent += edge.str_cost;
        }
    }
    return {nr_help_cors, nr_Es, ener_spent};
}


int main()
{
    int v, N, M;
    cin >> v >> N >> M;
    adj.resize(N + 1);
    while (M--)
    {
        int x, y;
        string obstacles;
        cin >> x >> y >> obstacles;
        const int cur_cost1 = get_cost1_str(obstacles);
        const int cur_cost2 = get_cost2_str(obstacles);
        adj[x].emplace_back(x, y, cur_cost1, cur_cost2);
        adj[y].emplace_back(y, x, cur_cost1, cur_cost2);
        edges.emplace_back(x, y, cur_cost1, cur_cost2);
        edges.emplace_back(y, x, cur_cost1, cur_cost2);
    }
    if (v == 1)
    {
        was_vis.resize(N + 1);
        dfs(1);
        cout << nr_good;
        return 0;
    }
    tree_depth.resize(N + 1), parent.resize(N + 1);
    iota(begin(parent), end(parent), 0);
    const auto res = Kruskal();
    if (v == 2)
    {
        cout << res[0] << "\n" << res[1];
        return 0;
    }
    cout << res[2];
}
