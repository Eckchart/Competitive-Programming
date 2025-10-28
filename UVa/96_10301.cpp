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
const double eps = 1e-6;
vector<int> parent, comp_size;


struct Ring
{
    pdd cent;
    double rad;
    int idx;
};


inline void make_comp(const int ring_idx)
{
    parent[ring_idx] = ring_idx;
    comp_size[ring_idx] = 1;
}


int find_leader(const int ring_idx)
{
    if (parent[ring_idx] == ring_idx)
    {
        return ring_idx;
    }
    return parent[ring_idx] = find_leader(parent[ring_idx]);
}


void merge(const int ring_idx1, const int ring_idx2)
{
    int leader1 = find_leader(ring_idx1), leader2 = find_leader(ring_idx2);

    if (leader1 != leader2)
    {
        if (comp_size[leader1] < comp_size[leader2])
        {
            swap(leader1, leader2);
        }

        parent[leader2] = leader1;
        comp_size[leader1] += comp_size[leader2];
    }
}


int real_compare(const double a, const double b)
{
    if (fabs(a - b) <= eps)
    {
        return 0;
    }
    return a < b ? -1 : 1;
}


inline double sq(const double a)
{
    return a * a;
}


inline bool are_glued(const Ring &r1, const Ring &r2)
{
    if (r1.cent == r2.cent && r1.rad == r2.rad)
    {
        return true;
    }
    
    const pdd &cent1 = r1.cent, &cent2 = r2.cent;
    const double sq_dist = sq(cent1.first - cent2.first) + sq(cent1.second - cent2.second);

    return real_compare(sq(r1.rad + r2.rad), sq_dist) == 1 && real_compare(sq(r1.rad - r2.rad), sq_dist) == -1;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    while (cin >> n, ~n)
    {
        if (n == 0)
        {
            cout << "The largest component contains 0 rings.\n";
            continue;
        }
        
        parent.resize(n);
        comp_size.resize(n);

        vector<Ring> rings;
        for (int i = 0; i < n; ++i)
        {
            Ring r;
            cin >> r.cent.first >> r.cent.second >> r.rad;
            r.idx = i;
            
            rings.emplace_back(r);
            make_comp(r.idx);
        }

        for (int i = 0; i + 1 < n; ++i)
        {;
            for (int j = i + 1; j < n; ++j)
            {
                const Ring &r1 = rings[i], &r2 = rings[j];

                if (are_glued(r1, r2))
                {
                    merge(r1.idx, r2.idx);
                }
            }
        }

        // Apparently this gives a seg. fault if 'comp_size' has 0 elements, so we have to treat the
        // 'n = 0' case separately.
        const int max_nr_rings = *max_element(begin(comp_size), end(comp_size));
        cout << "The largest component contains " << max_nr_rings << (max_nr_rings == 1 ? " ring.\n" : " rings.\n");
    }
}
