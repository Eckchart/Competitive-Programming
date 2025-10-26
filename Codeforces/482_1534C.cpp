#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int M = 1e9 + 7;
vector<int> parent, tree_height;


int find_rep(const int node)
{
    if (parent[node] == node)
    {
        return node;
    }
    return parent[node] = find_rep(parent[node]);
}


void merge(int node1, int node2)
{
    node1 = find_rep(node1);
    node2 = find_rep(node2);
    if (node1 != node2)
    {
        if (tree_height[node1] < tree_height[node2])
        {
            swap(node1, node2);
        }
        tree_height[node1] += tree_height[node1] == tree_height[node2];
        parent[node2] = node1;
    }
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t;
    cin >> t;

    auto fast_exp = [](ll a, int b) -> ll
    {
        ll res{1};
        while (b)
        {
            if (b & 1)
            {
                res = (res * a) % M;
            }
            a = (a * a) % M;
            b >>= 1;
        }
        return res;
    };

    while (t--)
    {
        int n;
        cin >> n;

        parent.resize(n + 1), tree_height.resize(n + 1);
        iota(begin(parent), end(parent), 0);
        vector<int> p1(n), p2(n);
        for (auto &nr : p1)
        {
            cin >> nr;
        }
        for (auto &nr : p2)
        {
            cin >> nr;
        }

        for (int i = 0; i < n; ++i)
        {
            merge(p1[i], p2[i]);
        }
        int nr_CCs{};
        for (int i = 1; i <= n; ++i)
        {
            nr_CCs += i == find_rep(i);
        }

        cout << fast_exp(2, nr_CCs) << "\n";
    }
}
