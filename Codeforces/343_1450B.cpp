#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
vector<int> parent, tree_rank;


inline void make_set()
{
    iota(begin(parent), end(parent), 0);
}


inline int find_root(const int vertex)
{
    if (vertex == parent[vertex])
    {
        return vertex;
    }
    return parent[vertex] = find_root(parent[vertex]);
}


void unite_sets(int node1, int node2)
{
    node1 = find_root(node1);
    node2 = find_root(node2);
    
    if (node1 != node2)
    {
        if (tree_rank[node1] < tree_rank[node2])
        {
            swap(node1, node2);
        }

        parent[node2] = node1;
        tree_rank[node1] += tree_rank[node2];
    }
}


inline int get_manh(const pi &pnt1, const pi &pnt2)
{
    return abs(pnt1.first - pnt2.first) + abs(pnt1.second - pnt2.second);
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n, k;
        cin >> n >> k;
        parent.assign(n, 0), tree_rank.assign(n, 1);
        make_set();

        vector<pi> points(n);
        for (pi &point : points)
        {
            cin >> point.first >> point.second;
        }

        vector<pi> cnt_can_capture;
        vector<vector<int>> pnts_can_capture(n);
        for (int pnt = 0; pnt < n; ++pnt)
        {
            int cur_cnt_captured = 0;
            for (int pnt2 = 0; pnt2 < n; ++pnt2)
            {
                if (pnt2 == pnt)
                {
                    continue;
                }

                if (get_manh(points[pnt], points[pnt2]) <= k)
                {
                    ++cur_cnt_captured;
                    pnts_can_capture[pnt].emplace_back(pnt2);
                }
            }

            cnt_can_capture.push_back({cur_cnt_captured, pnt});
        }
        sort(begin(cnt_can_capture), end(cnt_can_capture), greater<pi>());

        int nr_ops = 0;
        for (const auto &cur_max_pnt : cnt_can_capture)
        {
            if (parent[cur_max_pnt.second] != cur_max_pnt.second)
            {
                continue;
            }
            ++nr_ops;
            
            for (const auto &pnt_captured : pnts_can_capture[cur_max_pnt.second])
            {
                if (parent[pnt_captured] != pnt_captured)
                {
                    continue;
                }
                unite_sets(cur_max_pnt.second, pnt_captured);
            }
            
            if (tree_rank[find_root(0)] == n)
            {
                break;
            }
        }

        cout << (tree_rank[find_root(0)] == n ? nr_ops : -1) << "\n";
    }
}
