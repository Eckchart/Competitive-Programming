#include <fstream>
#include <iostream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <tuple>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
const int MAX_NR_NODES = 1e2;
bitset<MAX_NR_NODES + 1> is_visited;
int extra[MAX_NR_NODES + 1];
int N, M, nr_CCs;
vector<vector<int>> CCs, adj(MAX_NR_NODES + 1);


bool comp(const int node1, const int node2)
{
    return extra[node1] < extra[node2];
}


void dfs(const int vertex)
{
    is_visited[vertex] = 1;
    CCs.back().emplace_back(vertex);

    for (const int &adj_node : adj[vertex])
    {
        if (!is_visited[adj_node])
        {
            dfs(adj_node);
        }
    }
}


void get_CCs()
{
    for (int node = 1; node <= N; ++node)
    {
        if (!is_visited[node])
        {
            CCs.push_back(vector<int>());
            ++nr_CCs;
            dfs(node);
        }
    }
}


int main()
{
    ifstream cin("conexidad.in");
    ofstream cout("conexidad.out");

    cin >> N >> M;

    while (M--)
    {
        int x, y;
        cin >> x >> y;

        adj[x].emplace_back(y);
        adj[y].emplace_back(x);
    }

    get_CCs();
    sort(begin(CCs), end(CCs), [](const vector<int> &CC1, const vector<int> &CC2)
    {
        return CC1.size() > CC2.size();
    });
    for (auto &CC : CCs)
    {
        sort(begin(CC), end(CC), comp);
    }

    vector<pii> added_edges;
    for (int CC = 1; CC < nr_CCs; ++CC)
    {
        added_edges.push_back({CCs.front().front(), CCs[CC].front()});
        ++extra[CCs.front().front()], ++extra[CCs[CC].front()];
        CCs.front().insert(end(CCs.front()), begin(CCs[CC]), end(CCs[CC]));
        sort(begin(CCs.front()), end(CCs.front()), comp);
    }

    cout << *max_element(extra + 1, extra + N + 1) << "\n" << nr_CCs - 1 << "\n";
    for (const pii &added_edge : added_edges)
    {
        cout << added_edge.first << " " << added_edge.second << "\n";
    }
}


// ID: #2968.
