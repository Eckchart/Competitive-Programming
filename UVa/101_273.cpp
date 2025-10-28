#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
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
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;
vector<int> parent, tree_depth;


inline pii operator-(const pii &p1, const pii &p2)
{
    return {p1.first - p2.first, p1.second - p2.second};
}


inline int cross_product(const pii &p1, const pii &p2)
{
    return p1.first * p2.second - p1.second * p2.first;
}


inline int sq(const int a)
{
    return a * a;
}


inline int sq_mag(const pii &p)
{
    return sq(p.first) + sq(p.second);
}


int CCW(const pii &p0, const pii &p1, const pii &p2)
{
    const pii v1(p1 - p0), v2(p2 - p0);
    if (cross_product(v1, v2) > 0)
    {
        return +1;
    }
    if (cross_product(v1, v2) < 0)
    {
        return -1;
    }
    if (v1.first * v2.first < 0 || v1.second * v2.second < 0)
    {
        return -1;
    }
    if (sq_mag(v1) < sq_mag(v2))
    {
        return +1;
    }

    return 0;
}


bool seg_seg_intersect(const pii &p1, const pii &p2, const pii &p3, const pii &p4)
{
    bool x = p1 == p2, y = p3 == p4;
    if (x && y)
    {
        return p1 == p3;
    }
    if (x)
    {
        return CCW(p3, p4, p1) == 0;
    }
    if (y)
    {
        return CCW(p1, p2, p3) == 0;
    }

    return CCW(p1, p2, p3) * CCW(p1, p2, p4) <= 0 && CCW(p3, p4, p1) * CCW(p3, p4, p2) <= 0;
}


inline void make_set(const int idx_straw)
{
    parent[idx_straw] = idx_straw;
}


int find_leader(const int idx_straw)
{
    if (parent[idx_straw] == idx_straw)
    {
        return idx_straw;
    }
    return parent[idx_straw] = find_leader(parent[idx_straw]);
}


void merge(int idx_straw1, int idx_straw2)
{
    idx_straw1 = find_leader(idx_straw1), idx_straw2 = find_leader(idx_straw2);

    if (idx_straw1 != idx_straw2)
    {
        if (tree_depth[idx_straw1] < tree_depth[idx_straw2])
        {
            swap(idx_straw1, idx_straw2);
        }

        parent[idx_straw2] = idx_straw1;
        if (tree_depth[idx_straw1] == tree_depth[idx_straw2])
        {
            ++tree_depth[idx_straw1];
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        static int nr_straws;
        cin >> nr_straws;

        vector<pair<pii, pii>> straws(nr_straws + 1);
        for (int i = 1; i <= nr_straws; ++i)
        {
            pair<pii, pii> &straw = straws[i];
            cin >> straw.first.first >> straw.first.second >> straw.second.first >> straw.second.second;
        }

        parent.assign(nr_straws + 1, 0);
        tree_depth.assign(nr_straws + 1, 0);
        for (int straw = 1; straw <= nr_straws; ++straw)
        {
            make_set(straw);
        }
        for (int i = 1; i <= nr_straws; ++i)
        {
            for (int j = i + 1; j <= nr_straws; ++j)
            {
                const auto &straw1 = straws[i], &straw2 = straws[j];
                
                if (seg_seg_intersect(straw1.first, straw1.second, straw2.first, straw2.second))
                {
                    merge(i, j);
                }
            }
        }

        int a, b;
        while (true)
        {
            cin >> a >> b;
            if (a + b == 0)
            {
                break;
            }

            cout << (find_leader(a) == find_leader(b) ? "CONNECTED" : "NOT CONNECTED") << "\n";
        }
        if (t)
        {
            cout << "\n";
        }
    }
}


// Can also be solved with transitive closure.
