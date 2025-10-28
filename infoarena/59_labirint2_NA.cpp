#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_DIM = 1e3;


int main()
{
    ifstream cin("labirint2.in");
    ofstream cout("labirint2.out");

    int N, M;
    cin >> N >> M;

    char A[MAX_DIM + 1][MAX_DIM + 1];
    for (int i = 1; i <= N; ++i)
    {
        cin >> (A[i] + 1);
    }

    vector<vector<vector<int>>> min_dist(2, vector<vector<int>>(N + 1, vector<int>(M + 1)));

    auto is_in_mat = [&](const pi &pos) -> bool
    {
        return pos.first >= 1 && pos.first <= N && pos.second >= 1 && pos.second <= M;
    };

    auto bfs = [&](const pi &start_node, const bool option) -> void
    {
        queue<pi> nodes;
        nodes.emplace(start_node);
        min_dist[option][start_node.first][start_node.second] = 1;
        while (!nodes.empty())
        {
            const auto cur_node = nodes.front();
            nodes.pop();

            for (const int dx : {-1, 0, 1})
            {
                for (const int dy : {-1, 0, 1})
                {
                    if ((!dx && dy) || (dx && !dy))
                    {
                        const pi adj_node = {cur_node.first + dx, cur_node.second + dy};
                        if (!is_in_mat(adj_node) || min_dist[option][adj_node.first][adj_node.second])
                        {
                            continue;
                        }
                        if (A[adj_node.first][adj_node.second] == '1')
                        {
                            min_dist[option][adj_node.first][adj_node.second] = min_dist[option][cur_node.first][cur_node.second] + 1;
                            continue;
                        }

                        min_dist[option][adj_node.first][adj_node.second] = min_dist[option][cur_node.first][cur_node.second] + 1;
                        nodes.emplace(adj_node);
                    }
                }
            }
        }
    };

    bfs({1, 1}, 0);
    bfs({N, M}, 1);

    const int d0 = min_dist[0][N][M];
    for (int i = 1; i <= N; ++i)
    {
        for (int j = 1; j <= M; ++j)
        {
            if (A[i][j] == 0)
            {
                cout << "0";
            }
            // If we can't even reach a certain node (call it (i, j)) if it were made to be 0,
            // then the answer is 0, because obviously (if you think about it for just a second)
            // the minimum distance between (1, 1) and (N, M) will still be 'd0' (it will not have
            // changed), because we can't even reach (i, j), so it can't affect the initial answer
            // even if it were made 0.
            // BTW, if we have a path from (1, 1) to (i, j), then that also implies that we have a
            // path from (N, M) to (i, j) (and vice-versa), because there is always a path from
            // (1, 1) to (N, M) (written in the problem statement), and so we could just go like:
            // (N, M) -> (1, 1) -> (i, j), or (1, 1) -> (N, M) -> (i, j), respectively.
            else 
            {
                cout << (min_dist[0][i][j] + min_dist[1][i][j] - 1 < d0 && min_dist[0][i][j]);
            }
        }
        cout << "\n";
    }
}
