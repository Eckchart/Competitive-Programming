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
ifstream cin("arhipelag.in");
ofstream cout("arhipelag.out");
#endif
#define cin ::cin
#define cout ::cout
int N, M;
vector<vector<int>> mat;
vector<vector<bool>> was_vis;
vector<pi> ints_x1, ints_y1;
vector<int> total_cost_x, total_cost_y;
// tl - topleft, br - botright.
pi tl, br;
int nr_islands;


// I *LOVE* Stack OverFl0w!
void bfs(const int x, const int y)
{
    queue<pi> coords;
    coords.emplace(x, y);
    while (!coords.empty())
    {
        int cur_x, cur_y;
        tie(cur_x, cur_y) = coords.front();
        coords.pop();
        tl = min(tl, {cur_x, cur_y});
        br = max(br, {cur_x, cur_y});
        static const pi ds[] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};
        for (const auto &d : ds)
        {
            const int nx = cur_x + d.first, ny = cur_y + d.second;
            if (nx < 0 || nx >= N || ny < 0 || ny >= M || was_vis[nx][ny] || mat[nx][ny] ^ 1)
            {
                continue;
            }
            was_vis[nx][ny] = true;
            coords.emplace(nx, ny);
        }
    }
}


void get_islands()
{
    was_vis.resize(N, vector<bool>(M));
    for (int i = 0; i < N; ++i)
    {
        for (int j = 0; j < M; ++j)
        {
            if (was_vis[i][j] || mat[i][j] ^ 1)
            {
                continue;
            }
            ++nr_islands;
            tl = {1e9, 1e9}, br = {-1e9, -1e9};
            bfs(i, j);
            total_cost_x[0] += tl.first;
            total_cost_y[0] += tl.second;
            ints_x1.emplace_back(tl.first, br.first);
            ints_y1.emplace_back(tl.second, br.second);
        }
    }
}


int main()
{
    cin >> N >> M;
    total_cost_x.resize(N);
    total_cost_y.resize(M);
    mat.resize(N, vector<int>(M));
    for (auto &row : mat)
    {
        for (auto &nr : row)
        {
            cin >> nr;
        }
    }
    get_islands();
    auto ints_x2 = ints_x1, ints_y2 = ints_y1;
    sort(begin(ints_x1), end(ints_x1));
    sort(begin(ints_x2), end(ints_x2), [](const pi &e1, const pi &e2)
    {
        return e1.second < e2.second;
    });
    sort(begin(ints_y1), end(ints_y1));
    sort(begin(ints_y2), end(ints_y2), [](const pi &e1, const pi &e2)
    {
        return e1.second < e2.second;
    });
    // X
    // x < x1
    int p1{};
    for ( ; p1 < nr_islands && 0 == ints_x1[p1].first; ++p1)
        ;
    // x > x2
    int p2{};
    for ( ; p2 < nr_islands && ints_x2[p2].second == 0; ++p2)
        ;
    for (int x = 1; x < N; ++x)
    {
        total_cost_x[x] = total_cost_x[x - 1] - (nr_islands - p1) + (p2);
        for ( ; p1 < nr_islands && x == ints_x1[p1].first; ++p1)
            ;
        for ( ; p2 < nr_islands && ints_x2[p2].second == x; ++p2)
            ;
    }
    // Y
    // y < y1
    for (p1 = 0; p1 < nr_islands && 0 == ints_y1[p1].first; ++p1)
        ;
    // y > y2
    for (p2 = 0; p2 < nr_islands && ints_y2[p2].second == 0; ++p2)
        ;
    for (int y = 1; y < M; ++y)
    {
        total_cost_y[y] = total_cost_y[y - 1] - (nr_islands - p1) + (p2);
        for ( ; p1 < nr_islands && y == ints_y1[p1].first; ++p1)
            ;
        for ( ; p2 < nr_islands && ints_y2[p2].second == y; ++p2)
            ;
    }
    int min_sum(2e9);
    pi min_sol;
    for (int x = 0; x < N; ++x)
    {
        for (int y = 0; y < M; ++y)
        {
            if (mat[x][y])
            {
                continue;
            }
            if (total_cost_x[x] + total_cost_y[y] < min_sum)
            {
                min_sum = total_cost_x[x] + total_cost_y[y];
                min_sol = {x, y};
            }
        }
    }
    cout << ++min_sol.first << " " << ++min_sol.second;
}
