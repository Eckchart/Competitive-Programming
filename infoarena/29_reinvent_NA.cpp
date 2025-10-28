#include <queue>
#include <vector>
#include <fstream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_NR_NODES = 1e5;
vector<vector<int>> adj;
queue<int> nodes;
int dist[MAX_NR_NODES + 1], marked_by[MAX_NR_NODES + 1];


ofstream cout("reinvent.out");
void bfs()
{
    while (!nodes.empty())
    {
        int cur_node = nodes.front();
        nodes.pop();

        for (const int &adj_node : adj[cur_node])
        {
            if (dist[adj_node] == 0)
            {
                dist[adj_node] = dist[cur_node] + 1;
                marked_by[adj_node] = marked_by[cur_node];
                nodes.emplace(adj_node);
            }
            else if (marked_by[cur_node] != marked_by[adj_node])
            {
                cout << dist[cur_node] + dist[adj_node] - 1;
                exit(0);
            }
        }
    }
}


int main()
{
    ifstream cin("reinvent.in");

    int N, M, X;
    cin >> N >> M >> X;
    adj.resize(N + 1);
    
    while (M--)
    {
        int i, j;
        cin >> i >> j;

        adj[i].emplace_back(j);
        adj[j].emplace_back(i);
    }
    while (X--)
    {
        int node;
        cin >> node;

        marked_by[node] = node;
        nodes.emplace(node);
        dist[node] = 1;
    }

    bfs();
}

// done
