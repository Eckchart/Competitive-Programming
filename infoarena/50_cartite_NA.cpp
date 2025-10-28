#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ifstream cin("cartite.in");
    ofstream cout("cartite.out");

    int p, M, N, xc, yc;
    cin >> p >> M >> N >> xc >> yc;

    switch (p)
    {
    case 1:
    {
        int K;
        cin >> K;
        
        auto is_in_mat = [&](const int x, const int y) -> bool
        {
            return x >= 1 && x <= M && y >= 1 && y <= N;
        };

        vector<vector<int>> mat(M + 1, vector<int>(N + 1));
        while (K--)
        {
            int x, y, rad;
            cin >> x >> y >> rad;

            switch (rad)
            {
            case 2:
                for (const int dx : {-2, 0, 2})
                {
                    for (const int dy : {-2, 0, 2})
                    {
                        if (((dx && !dy) || (!dx && dy)) && is_in_mat(x + dx, y + dy))
                        {
                            mat[x + dx][y + dy] = -1;
                        }
                    }
                }
                for (const int dx : {-1, 1})
                {
                    for (const int dy : {-1, 1})
                    {
                        if (is_in_mat(x + dx, y + dy))
                        {
                            mat[x + dx][y + dy] = -1;
                        }
                    }
                }
            case 1:
                for (const int dx : {-1, 0, 1})
                {
                    for (const int dy : {-1, 0, 1})
                    {
                        if (((dx && !dy) || (!dx && dy)) && is_in_mat(x + dx, y + dy))
                        {
                            mat[x + dx][y + dy] = -1;
                        }
                    }
                }

            default:  // rad = 0
                mat[x][y] = -1;
            }
        }

        int G;
        cin >> G;

        while (G--)
        {
            int a, b, c, d;
            cin >> a >> b >> c >> d;

            if (mat[a][b] != -1)
            {
                mat[a][b] = 1;
            }
            if (mat[c][d] != -1)
            {
                mat[c][d] = 1;
            }
        }

        auto bfs = [&]() -> array<int, 3>
        {
            queue<array<int, 3>> poss;
            poss.push({xc, yc, 0});
            mat[xc][yc] = -2;

            while (!poss.empty())
            {
                const auto cur_pos = poss.front();
                poss.pop();

                for (const int dx : {-1, 0, 1})
                {
                    for (const int dy : {-1, 0, 1})
                    {
                        const int new_x = cur_pos[0] + dx, new_y = cur_pos[1] + dy;
                        if (((dx && !dy) || (!dx && dy)) && is_in_mat(new_x, new_y) && mat[new_x][new_y] >= 0)
                        {
                            if (mat[new_x][new_y] == 1)
                            {
                                return {new_x, new_y, cur_pos[2] + 1};
                            }
                            
                            mat[new_x][new_y] = -2;
                            poss.push({new_x, new_y, cur_pos[2] + 1});
                        }
                    }
                }
            }
                /* assert(false); */
        };
        
        // 'mat[xc][yc]' cannot be -1, so the only possibility left is for it to be 1 (i.e. what we want).
        if (mat[xc][yc])
        {
            cout << xc << " " << yc << " 0";
        }
        else
        {
            const auto res = bfs();
            for (const int idx : {0, 1, 2})
            {
                cout << res[idx] << " ";
            }
        }
            
        break;
    }
    
    default:  // p = 2
    {
        int K;
        cin >> K;

        while (K--)
        {
            int redundant;
            for (int i = 0; i < 3; ++i)
            {
                cin >> redundant;
            }
        }

        int G;
        cin >> G;

        vector<vector<vector<int>>> edges_of_node(M + 1, vector<vector<int>>(N + 1));
        vector<pair<pi, pi>> edges(G);
        while (G--)
        {
            int a, b, c, d;
            cin >> a >> b >> c >> d;

            edges[G] = {{a, b}, {c, d}};
            edges_of_node[a][b].emplace_back(G);
            edges_of_node[c][d].emplace_back(G);
        }

        // Hierholzer's algorithm (done iteratively).
        stack<pi> cur_simple_cycle;
        cur_simple_cycle.emplace(edges.front().first);
        vector<pi> res;
        while (!cur_simple_cycle.empty())
        {
            const pi cur_node = cur_simple_cycle.top();
            if (edges_of_node[cur_node.first][cur_node.second].empty())
            {
                cur_simple_cycle.pop();
                res.emplace_back(cur_node);
            }
            else
            {
                const int edge_idx = edges_of_node[cur_node.first][cur_node.second].back();
                edges_of_node[cur_node.first][cur_node.second].pop_back();
                if (edges[edge_idx].first.first)
                {
                    cur_simple_cycle.emplace(cur_node == edges[edge_idx].first ? edges[edge_idx].second : edges[edge_idx].first);
                    edges[edge_idx].first.first = 0;
                }
            }
        }

        for (const pi &node_coords : res)
        {
            cout << node_coords.first << " " << node_coords.second << "\n";
        }
    }
    }
}
