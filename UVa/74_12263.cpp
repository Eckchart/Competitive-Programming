#include <iostream>
#include <fstream>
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
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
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


void Kahn(const int n, const vector<vector<int>> &adj, vector<int> &in_degree)
{
    vector<int> top_sort;
    queue<int> in0_nodes;
    for (int team = 1; team <= n; ++team)
    {
        if (in_degree[team] == 0)
        {
            in0_nodes.emplace(team);
        }
    }

    int nr_vis_nodes = 0;
    while (!in0_nodes.empty())
    {
        const int cur_node = in0_nodes.front();
        in0_nodes.pop();
        top_sort.emplace_back(cur_node);
        
        for (const int &adj_node : adj[cur_node])
        {
            if (--in_degree[adj_node] == 0)
            {
                in0_nodes.emplace(adj_node);
            }
        }

        ++nr_vis_nodes;
    }

    if (nr_vis_nodes != n)
    {
        cout << "IMPOSSIBLE\n";
    }
    else
    {
        for (int i = 0; i < n - 1; ++i)
        {
            cout << top_sort[i] << " ";
        }
        cout << top_sort.back() << "\n";
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<int> place_of(n + 1), team_at(n + 1);
        for (int place = 1; place <= n; ++place)
        {
            int team;
            cin >> team;

            team_at[place] = team;
            place_of[team] = place;
        }
        vector<int> in_degree(n + 1);
        vector<vector<int>> adj(n + 1);
        for (int place = 1; place <= n; ++place)
        {
            for (int lower_place = place + 1; lower_place <= n; ++lower_place)
            {
                ++in_degree[team_at[lower_place]];
                adj[team_at[place]].emplace_back(team_at[lower_place]);
            }
        }

        int m;
        cin >> m;

        while (m--)
        {
            int team1, team2;
            cin >> team1 >> team2;

            if (place_of[team1] < place_of[team2])
            {
                swap(team1, team2);
            }
            adj[team2].erase(find(begin(adj[team2]), end(adj[team2]), team1));
            adj[team1].emplace_back(team2);
            --in_degree[team1], ++in_degree[team2];
        }

        Kahn(n, adj, in_degree);
    }
}
